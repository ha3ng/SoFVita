// SPDX-License-Identifier: GPL-2.0-or-later
namespace ref042 {
namespace {
// k-bit field at stream bit p: the LE u32 at byte p/8, shifted by p%8, masked (k <= 25).
// Bytes beyond the data read as zero.
struct BitStream
{
	const uint8_t *d;
	size_t n;
	uint32_t p = 0;
	uint32_t Read(uint32_t k)
	{
		if (k == 0)
			return 0;
		size_t o = p >> 3;
		uint32_t v = 0;
		for (int i = 0; i < 4; i++)
			if (o + i < n)
				v |= (uint32_t)d[o + i] << (8 * i);
		v >>= (p & 7);
		p += k;
		return k >= 32 ? v : (v & ((1u << k) - 1u));
	}
};
} // namespace

uint32_t DecodePositionStream(const uint8_t *data, size_t size, uint32_t nApos, uint32_t nFrames,
	const uint8_t bits[3], const float scale[3], const float offset[3], float *out)
{
	BitStream bs{data, size};
	std::memset(out, 0, sizeof(float) * 3 * nApos * nFrames);
	if (nFrames == 1)
	{
		for (uint32_t v = 0; v < nApos; v++)
			for (int a = 0; a < 3; a++)
				out[v * 3 + a] = offset[a] + (float)bs.Read(bits[a]) * scale[a];
		return bs.p;
	}
	const size_t fstride = (size_t)nApos * 3; // frame-major output
	uint32_t R = 1;
	for (uint32_t v = 0; v < nApos; v++)
	{
		if ((int64_t)(1ull << R) <= (int64_t)v - 1)
			R++;
		uint32_t mode = bs.Read(2);
		if (mode == 0)
		{
			int32_t val[3];
			uint32_t w[3];
			for (int a = 0; a < 3; a++)
			{
				val[a] = (int32_t)bs.Read(bits[a]);
				w[a] = bs.Read(4);
			}
			for (int a = 0; a < 3; a++)
				out[v * 3 + a] = offset[a] + (float)val[a] * scale[a];
			for (uint32_t f = 1; f < nFrames; f++)
			{
				for (int a = 0; a < 3; a++)
					if (w[a])
						val[a] += (int32_t)bs.Read(w[a] + 1) - (int32_t)(1u << w[a]);
				for (int a = 0; a < 3; a++)
					out[f * fstride + v * 3 + a] = offset[a] + (float)val[a] * scale[a];
			}
		}
		else // modes 1, 2, 3: relative to an earlier vertex (2/3 decode as 1)
		{
			uint32_t ref = bs.Read(R);
			uint32_t M = bs.Read(4);
			uint32_t w[3];
			int32_t mn[3] = {0, 0, 0};
			for (int a = 0; a < 3; a++)
			{
				w[a] = bs.Read(4);
				if (M)
				{
					int32_t mag = (int32_t)bs.Read(M);
					uint32_t sign = bs.Read(1);
					mn[a] = sign ? -mag : mag;
				}
			}
			for (uint32_t f = 0; f < nFrames; f++)
				for (int a = 0; a < 3; a++)
				{
					uint32_t u = w[a] ? bs.Read(w[a]) : 0;
					float rp = ref < nApos ? out[f * fstride + ref * 3 + a] : 0.0f;
					out[f * fstride + v * 3 + a] = rp + (float)(mn[a] + (int32_t)u) * scale[a];
				}
		}
	}
	return bs.p;
}

}
