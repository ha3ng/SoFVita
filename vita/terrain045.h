/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 * Copyright (C) 2026 OpenMerc contributors
 *
 * OpenMerc GL3 renderer: terrain sets of Soldier of Fortune (the scrolling
 * landscape and the drifting clouds outside the train of trn1). Selection of
 * env/<name>.trn through SPEC-002 slot 0x38, the .trn layout as the renderer
 * reads it, the ring of rows regenerated in front of the viewer, the per-frame
 * scroll, fade and drawing inside the world pass, and the clouds.
 *
 * Implements: SPEC-410 (Terrain sets), SPEC-144 (.trn), SPEC-002 (slot 0x38),
 *             SPEC-413 (r_speeds tp field)
 */


// Vita fixed-function backend. Keep the original terrain reader and generator.
// Separate random stream so drawing the landscape never changes gameplay.
static unsigned seed045;
static float FlRand(float a,float b){
 seed045=seed045*1664525u+1013904223u;
 return a+(b-a)*(seed045>>8)*(1.f/16777216);
}
typedef struct {char path[128];GLuint id;} LandImage045;
static LandImage045 land045[32];
static int count045;
static LandImage045 *TerrainImage(const char *name){
 if(strncasecmp(name,"textures/",9)||strstr(name,"..")||strlen(name)>120)return NULL;
 char path[128];snprintf(path,sizeof path,"%s%s",name,strcasecmp(name+strlen(name)-4,".m32")?".m32":"");
 for(int i=0;i<count045;i++)if(!strcasecmp(path,land045[i].path))return &land045[i];
 if(count045==32)return NULL;
 void*raw=NULL;int n=FS_LoadFile(path,&raw);GLuint id=0;
 if(n>=900){
  int*h=raw,w=h[129],ht=h[145],off=h[161];
  if(w>0&&ht>0&&w<=1024&&ht<=1024&&off>=768&&off<=n-4*w*ht)
   id=upload(w,ht,(byte*)raw+off,1);
 }
 free(raw);if(!id){Com_Printf("TRN045 missing %s\n",path);return NULL;}
 LandImage045*p=&land045[count045++];strcpy(p->path,path);p->id=id;return p;
}
#define TRN_HEADER_SIZE 88
#define TRN_GROUP_SIZE 52
#define TRN_COLUMN_SIZE 68
#define TRN_MAX_ROWS 1024
#define TRN_MAX_COLUMNS 256
#define TRN_NUM_CLOUDS 32
#define TRN_CLOUD_EXTENT 16383.0f
#define TRN_CLOUD_WRAP 32766.0f

typedef struct
{
	LandImage045 *image;
	float threshold;    /* cumulative selection threshold */
	float sdiv, tdiv;   /* units per texture repeat */
	float fixs, fixt;   /* fixed repeat counts (non-zero overrides) */
	byte whole;         /* whole-repeat flag */
} trnentry_t;

typedef struct
{
	int numentries;
	trnentry_t *entries;
} trnslot_t;

typedef struct
{
	int slot;
	float ymin, ymax, zmin, zmax;
	int flags;          /* 0x2: mirror the texture */
	float lw[4];        /* lateral wave f1, f2, a1, a2 */
	float hw[4];        /* height wave f1, f2, a1, a2 */
} trncolumn_t;

typedef struct
{
	vec3_t pos;
	float s0, s1, t0, t1;
	trnentry_t *entry;
	float bright;
	qboolean behind;
} trnvert_t;

typedef struct
{
	vec3_t centre;
	vec3_t corner[4];
	vec3_t vel;
} trncloud_t;

static struct
{
	qboolean loaded;
	qboolean active;    /* header byte 1 */
	qboolean built;

	int numrows;        /* N */
	int numcols;        /* M */
	float speed;
	float fogstart, fogend;
	float fogcolor[3];
	byte clearflag;

	int spacing;        /* S of group 0 */
	float latoffset, hgtoffset;
	trncolumn_t *columns;  /* group 0 */

	int numslots;
	trnslot_t *slots;

	trnvert_t *verts;   /* numrows x numcols, ring of rows */
	int rear;           /* index of the rearmost row */
	float prevclock;

	trncloud_t clouds[TRN_NUM_CLOUDS];
	LandImage045 *cloudimage;
} trn;

static void
freeLand045(void)
{
	int i;

	if (trn.slots)
	{
		for (i = 0; i < trn.numslots; i++)
		{
			free(trn.slots[i].entries);
		}
	}

	free(trn.slots);
	free(trn.columns);
	free(trn.verts);
	memset(&trn, 0, sizeof(trn));
}

/* ------------------------------------------------------------------
 * file
 * ------------------------------------------------------------------ */

typedef struct
{
	const byte *p, *end;
	qboolean bad;
} trnreader_t;

static int
RdInt(trnreader_t *r)
{
	int v;

	if (r->p + 4 > r->end)
	{
		r->bad = true;
		return 0;
	}

	memcpy(&v,r->p,4);
	r->p += 4;
	return v;
}

static float
RdFloat(trnreader_t *r)
{
	float v;

	if (r->p + 4 > r->end)
	{
		r->bad = true;
		return 0;
	}

	memcpy(&v,r->p,4);
	r->p += 4;
	return v;
}

static byte
RdByte(trnreader_t *r)
{
	if (r->p + 1 > r->end)
	{
		r->bad = true;
		return 0;
	}

	return *r->p++;
}

static void
RdString(trnreader_t *r, char *out, size_t size)
{
	size_t n = 0;

	while ((r->p < r->end) && *r->p)
	{
		if (n + 1 < size)
		{
			out[n++] = *r->p;
		}

		r->p++;
	}

	out[n] = 0;

	if (r->p >= r->end)
	{
		r->bad = true;
		return;
	}

	r->p++; /* NUL */
}

/* the texture name of an entry: a trailing .m32 (any case) is removed; wall image or "notexture" */
static qboolean
Parse(const byte *buf, int len)
{
	trnreader_t r;
	int i, g, numgroups, numsprites;

	r.p = buf;
	r.end = buf + len;
	r.bad = false;

	if (len < TRN_HEADER_SIZE)
	{
		return false;
	}

	trn.active = buf[1] != 0;
	r.p = buf + 0x06;
	trn.numrows = RdInt(&r);
	trn.numcols = RdInt(&r);
	numgroups = RdInt(&r);
	numsprites = RdInt(&r);
	trn.numslots = RdInt(&r);
	trn.speed = RdFloat(&r);
	trn.fogstart = RdFloat(&r);
	trn.fogend = RdFloat(&r);
	trn.fogcolor[0] = RdFloat(&r);
	trn.fogcolor[1] = RdFloat(&r);
	trn.fogcolor[2] = RdFloat(&r);
	trn.clearflag = RdByte(&r);
	/* 0x33..0x57: six floats, the "sun" byte and vector, read without effect */
	r.p = buf + TRN_HEADER_SIZE;

	if ((trn.numrows < 2) || (trn.numrows > TRN_MAX_ROWS) || (trn.numcols < 2) ||
		(trn.numcols > TRN_MAX_COLUMNS) || (numgroups < 1) || (numgroups > 64) ||
		(numsprites < 0) || (numsprites > 1024) || (trn.numslots < 1) || (trn.numslots > 1024))
	{
		return false;
	}

	trn.columns = calloc(trn.numcols, sizeof(trncolumn_t));
	if(!trn.columns)return false;

	/* every group is parsed, only group 0 is used */
	for (g = 0; g < numgroups; g++)
	{
		const byte *grp = r.p;
		int spacing = RdInt(&r);
		float lat = RdFloat(&r);
		float hgt = RdFloat(&r);

		r.p = grp + TRN_GROUP_SIZE;

		if (g == 0)
		{
			trn.spacing = spacing;
			trn.latoffset = lat;
			trn.hgtoffset = hgt;
		}

		for (i = 0; i < trn.numcols; i++)
		{
			const byte *col = r.p;
			trncolumn_t c;
			int k;

			c.slot = RdInt(&r);
			RdInt(&r);
			c.ymin = RdFloat(&r);
			c.ymax = RdFloat(&r);
			c.zmin = RdFloat(&r);
			c.zmax = RdFloat(&r);
			RdFloat(&r);
			RdFloat(&r);
			c.flags = RdInt(&r);

			for (k = 0; k < 4; k++)
			{
				c.lw[k] = RdFloat(&r);
			}

			for (k = 0; k < 4; k++)
			{
				c.hw[k] = RdFloat(&r);
			}

			r.p = col + TRN_COLUMN_SIZE;

			if (g == 0)
			{
				trn.columns[i] = c;
			}
		}

		if (r.bad || (r.p > r.end))
		{
			return false;
		}
	}

	/* sprite section: parsed and discarded (terrain sprites are never drawn) */
	if(r.bad||r.end-r.p<4)return false;
 r.p += 4;

	for (i = 0; i < numsprites && !r.bad; i++)
	{
		int n = RdInt(&r), k;

		for (k = 0; (k < n) && !r.bad; k++)
		{
			char name[256];

			RdString(&r, name, sizeof(name));
			r.p += 20;
		}
	}

	/* texture section */
	if(r.bad||r.end-r.p<4)return false;
 r.p += 4;
	trn.slots = calloc(trn.numslots, sizeof(trnslot_t));
	if(!trn.slots)return false;

	for (i = 0; (i < trn.numslots) && !r.bad; i++)
	{
		int n = RdInt(&r), k;

		if ((n < 1) || (n > 256))
		{
			return false;
		}

		trn.slots[i].numentries = n;
		trn.slots[i].entries = calloc(n, sizeof(trnentry_t));
	if(!trn.slots[i].entries)return false;

		for (k = 0; (k < n) && !r.bad; k++)
		{
			trnentry_t *e = &trn.slots[i].entries[k];
			char name[256];

			RdString(&r, name, sizeof(name));
			e->threshold = RdFloat(&r);
			e->sdiv = RdFloat(&r);
			e->tdiv = RdFloat(&r);
			e->fixs = RdFloat(&r);
			e->fixt = RdFloat(&r);
			e->whole = RdByte(&r);

			if (!r.bad)
			{
				e->image = TerrainImage(name);
			}
		}
	}

	return !r.bad;
}

/* ------------------------------------------------------------------
 * landscape
 * ------------------------------------------------------------------ */

static trnvert_t *
Vert(int row, int col)
{
	return &trn.verts[row * trn.numcols + col];
}

static float
Dist(const vec3_t a, const vec3_t b)
{
	vec3_t d;

	VectorSubtract(a, b, d);
	return sqrtf(DotProduct(d, d));
}

/* one texture range (s or t) by the rules of SPEC-410 Texture coordinates */
static void
Range(float fixed, byte whole, float divisor, float length, float start, float *r0, float *r1)
{
	float q = (divisor != 0) ? length / divisor : 0;

	if (fixed != 0)
	{
		*r0 = 0;
		*r1 = fixed;
	}
	else if (whole)
	{
		*r0 = 0;
		*r1 = (float)(int)q; /* truncated toward zero */
	}
	else
	{
		*r0 = start;
		*r1 = start + q;
	}
}

/* generates row `row` at x with the game clock t; prev = the row 1 S behind it (-1: none) */
static void
GenerateRow(int row, float x, int prev, float t)
{
	int c;

	for (c = 0; c < trn.numcols; c++)
	{
		const trncolumn_t *col = &trn.columns[c];
		trnvert_t *v = Vert(row, c);
		float rnd;
		int k;

		v->pos[0] = x;
		v->pos[1] = FlRand(col->ymin, col->ymax) + col->lw[2] * sinf(col->lw[0] * t) +
			col->lw[3] * sinf(col->lw[1] * t) - trn.latoffset;
		v->pos[2] = FlRand(col->zmin, col->zmax) + col->hw[2] * sinf(col->hw[0] * t) +
			col->hw[3] * sinf(col->hw[1] * t) - trn.hgtoffset;

		/* texture: the first entry of the column's slot whose threshold is >= r */
		rnd = FlRand(0, 1);
		v->entry = NULL;

		if ((col->slot >= 0) && (col->slot < trn.numslots))
		{
			const trnslot_t *s = &trn.slots[col->slot];

			for (k = 0; k < s->numentries; k++)
			{
				if (s->entries[k].threshold >= rnd)
				{
					v->entry = &s->entries[k];
					break;
				}
			}
		}

		v->bright = 0;
		v->behind = false;
	}

	/* texture ranges, once per generated row (they need the neighbours) */
	for (c = 0; c < trn.numcols; c++)
	{
		const trncolumn_t *col = &trn.columns[c];
		trnvert_t *v = Vert(row, c);
		const trnentry_t *e = v->entry;
		float ls, lt;

		v->s0 = v->s1 = v->t0 = v->t1 = 0;

		if (!e)
		{
			continue;
		}

		/* the last column has no next vertex; its s range is never used */
		ls = (c + 1 < trn.numcols) ? Dist(v->pos, Vert(row, c + 1)->pos) : 0;
		Range(e->fixs, e->whole, e->sdiv, ls, v->pos[1], &v->s0, &v->s1);

		/* the row built first has no neighbour behind it: its t range only matters with fixed or
		   whole repeats until it is regenerated (it is the rearmost row) */
		lt = (prev >= 0) ? Dist(v->pos, Vert(prev, c)->pos) : 0;
		Range(e->fixt, e->whole, e->tdiv, lt, t, &v->t0, &v->t1);

		if (col->flags & 0x2)
		{
			float tmp = v->s0;

			v->s0 = v->s1;
			v->s1 = tmp;
			tmp = v->t0;
			v->t0 = v->t1;
			v->t1 = tmp;
		}
	}
}

static void
PlaceClouds(void)
{
	int i, j;

	for (i = 0; i < TRN_NUM_CLOUDS; i++)
	{
		trncloud_t *cl = &trn.clouds[i];
		float h, len;
		vec3_t d, p;
		int k;

		for (int attempt=0;attempt<1024;attempt++)
		{
			int near2000 = 0;
			qboolean reject = false;

			cl->centre[0] = FlRand(-TRN_CLOUD_EXTENT, TRN_CLOUD_EXTENT);
			cl->centre[1] = FlRand(-TRN_CLOUD_EXTENT, TRN_CLOUD_EXTENT);

			for (j = 0; j < i; j++)
			{
				float dx = trn.clouds[j].centre[0] - cl->centre[0];
				float dy = trn.clouds[j].centre[1] - cl->centre[1];
				float dd = sqrtf(dx * dx + dy * dy);

				if (dd < 800)
				{
					reject = true;
					break;
				}

				if ((dd < 2000) && (++near2000 >= 3))
				{
					reject = true;
					break;
				}
			}

			/* the lateral value is read from the first cloud of the list (SPEC-410 Clouds) */
			if (!reject && (fabsf(trn.clouds[0].centre[1]) > 8191) && (FlRand(0, 1) < 2.0f / 3.0f))
			{
				reject = true;
			}

			if (!reject)
			{
				break;
			}
		}

		cl->centre[2] = FlRand(3000, 5000);
		h = 2 * FlRand(1200, 1800);

		/* horizontal unit direction from two uniform values (third component taken as 0) */
		d[0] = FlRand(-1, 1);
		d[1] = FlRand(-1, 1);
		d[2] = 0;
		len = sqrtf(d[0] * d[0] + d[1] * d[1]);

		if (len > 0)
		{
			d[0] /= len;
			d[1] /= len;
		}
		else
		{
			d[0] = 1;
		}

		p[0] = d[1];
		p[1] = -d[0];
		p[2] = 0;

		for (k = 0; k < 4; k++)
		{
			static const float ab[4][2] = {{-1, -1}, {-1, 1}, {1, 1}, {1, -1}};
			int a;

			for (a = 0; a < 3; a++)
			{
				cl->corner[k][a] = cl->centre[a] + h * (ab[k][0] * d[a] + ab[k][1] * p[a]);
			}
		}

		cl->vel[0] = -400;
		cl->vel[1] = FlRand(-40, 40);
		cl->vel[2] = 0;
	}
}


extern const char *terrainSet045(void);
static void initLand045(void){
 freeLand045();for(int i=0;i<count045;i++)glDeleteTextures(1,&land045[i].id);
 count045=0;seed045=12345;
 const char*name=terrainSet045();
 if(!name||strcasecmp(name,"train"))return;
 void*raw=NULL;int n=FS_LoadFile("env/train.trn",&raw);
 int ok=n>=88&&*(byte*)raw==34&&Parse(raw,n)&&trn.active&&trn.spacing>0;
 free(raw);
 if(!ok||!(trn.verts=calloc(trn.numrows*trn.numcols,sizeof *trn.verts))){
  freeLand045();Com_Printf("TRN045 load failed\n");return;
 }
 PlaceClouds();
 for(int i=0;i<trn.numrows;i++)GenerateRow(i,(i-trn.numrows/2)*trn.spacing,i-1,gameTime);
 trn.cloudimage=TerrainImage("textures/uganda/cloud");
 trn.prevclock=gameTime;trn.built=true;
 Com_Printf("TRN045 rows=%d cols=%d textures=%d speed=%.0f\n",trn.numrows,trn.numcols,count045,trn.speed);
}
typedef struct {float p[3],uv[2],color[4];} LandV045;
static LandV045 landV045[6*256];
static void landBatch045(GLuint tex,int n){
 if(!n)return;
 glBindTexture(GL_TEXTURE_2D,tex);
 glVertexPointer(3,GL_FLOAT,sizeof(LandV045),landV045);
 glTexCoordPointer(2,GL_FLOAT,sizeof(LandV045),landV045[0].uv);
 glColorPointer(4,GL_FLOAT,sizeof(LandV045),landV045[0].color);
 glDrawArrays(GL_TRIANGLES,0,n);
}
static void drawLand045(void){
 if(!trn.built)return;
 float dt=fminf(.1f,fmaxf(0,gameTime-trn.prevclock));trn.prevclock=gameTime;
 int n=trn.numrows,m=trn.numcols;
 for(int i=0;i<n*m;i++)trn.verts[i].pos[0]-=trn.speed*dt;
 for(int i=0;i<n&&Vert(trn.rear,0)->pos[0]<eye[0]-n*trn.spacing*.5f;i++){
  int old=trn.rear;
  GenerateRow(old,Vert(old,0)->pos[0]+n*trn.spacing,(old+n-1)%n,gameTime);
  trn.rear=(old+1)%n;
 }
 for(int i=0;i<n*m;i++){
  trnvert_t*v=trn.verts+i;vec3_t d;VectorSubtract(v->pos,eye,d);
  v->bright=.5f*fmaxf(0,1-(fabsf(d[0])+fabsf(d[1]))*.0001f);
  v->behind=DotProduct(d,forward)<0;
 }
 glBindBuffer(GL_ARRAY_BUFFER,0);glActiveTexture(GL_TEXTURE0);glClientActiveTexture(GL_TEXTURE0);
 glEnable(GL_TEXTURE_2D);glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glEnableClientState(GL_COLOR_ARRAY);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.01f);
 static const int idx[]={0,1,2,0,2,3};
 for(int a=0;a<count045;a++){
  int used=0;
  for(int r=0;r<n;r++){
   int next=(r+1)%n;if(next==trn.rear)continue;
   for(int c=0;c<m-1;c++){
    trnvert_t*v=Vert(r,c),*w=Vert(next,c);
    if(!v->entry||v->entry->image!=land045+a||(v->behind&&v[1].behind&&w->behind&&w[1].behind))continue;
    if(used==1536){landBatch045(land045[a].id,used);used=0;}
    for(int j=0;j<6;j++){
     int k=idx[j];trnvert_t*p=(k<2?v:w)+(k==1||k==2);
     LandV045*o=landV045+used++;VectorCopy(p->pos,o->p);
     o->uv[0]=k<2?v->s0:v->s1;o->uv[1]=(k==1||k==2)?v->t1:v->t0;
     o->color[0]=.46f*p->bright;o->color[1]=.89f*p->bright;o->color[2]=p->bright;o->color[3]=1;
    }
   }
  }
  landBatch045(land045[a].id,used);
 }
 glDepthMask(GL_FALSE);
 int used=0;
for (int i = 0; i < TRN_NUM_CLOUDS; i++)
	{
		trncloud_t *cl = &trn.clouds[i];
		int k, a;

		for (k = 0; k < 4; k++)
		{
			VectorMA(cl->corner[k], dt, cl->vel, cl->corner[k]);
			cl->corner[k][2] = 2500 + 1000 * (TRN_CLOUD_EXTENT - fabsf(cl->corner[k][0])) / TRN_CLOUD_EXTENT;
		}

		VectorMA(cl->centre, dt, cl->vel, cl->centre);

		for (a = 0; a < 2; a++)
		{
			float shift = 0;

			if (cl->centre[a] > TRN_CLOUD_EXTENT)
			{
				shift = -TRN_CLOUD_WRAP;
			}
			else if (cl->centre[a] < -TRN_CLOUD_EXTENT)
			{
				shift = TRN_CLOUD_WRAP;
			}

			if (shift != 0)
			{
				cl->centre[a] += shift;

				for (k = 0; k < 4; k++)
				{
					cl->corner[k][a] += shift;
				}
			}
		}
	
  for(int j=0;j<6;j++){
   int b=idx[j];LandV045*o=landV045+used++;VectorCopy(cl->corner[b],o->p);
   o->uv[0]=b>=2;o->uv[1]=(b==1||b==2);
   for(int k=0;k<4;k++)o->color[k]=1;
  }
 }
 if(trn.cloudimage)landBatch045(trn.cloudimage->id,used);
 glDepthMask(GL_TRUE);glDisable(GL_BLEND);glDisable(GL_ALPHA_TEST);glDisableClientState(GL_COLOR_ARRAY);
 glColor4f(1,1,1,1);
}
