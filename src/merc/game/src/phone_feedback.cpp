// SPDX-License-Identifier: GPL-2.0-or-later
#if defined(__ANDROID__)
#include <jni.h>
#include <cmath>
#include "g_local.h"
#include "phone_feedback.h"
extern "C" void *SDL_GetAndroidJNIEnv(void);
extern "C" void *SDL_GetAndroidActivity(void);

void PhonePulse(edict_t *owner, int event, int amount)
{
    if (!g_edicts || owner != g_edicts+1 || !owner->inuse || !owner->client ||
        game.cinematic || amount <= 0 || event <= 0 || event > PHONE_ARMOR) return;
    JNIEnv *env = static_cast<JNIEnv *>(SDL_GetAndroidJNIEnv());
    if (!env || env->ExceptionCheck()) return;
    jobject activity = static_cast<jobject>(SDL_GetAndroidActivity());
    if (activity) {
        jclass cls = env->GetObjectClass(activity);
        if (cls) {
            jmethodID method = env->GetMethodID(cls,"gamePulse","(II)V");
            if (method) env->CallVoidMethod(activity,method,event,amount);
            env->DeleteLocalRef(cls);
        }
        env->DeleteLocalRef(activity);
    }
    if (env->ExceptionCheck()) env->ExceptionClear();
}
void PhoneBlast(const float *center, float magnitude)
{
    if (!g_edicts || !center || !g_edicts[1].inuse || !g_edicts[1].client) return;
    vec3_t delta;
    VectorSubtract(center,g_edicts[1].s.origin,delta);
    float distance = std::sqrt(DotProduct(delta,delta));
    float power = fminf(1.f,0.42f+fabsf(magnitude)*0.003f);
    float falloff = 1.f-distance/(420.f+power*620.f);
    if (falloff > 0.06f) PhonePulse(g_edicts+1,PHONE_BLAST,int(100*power*falloff));
}
#endif
