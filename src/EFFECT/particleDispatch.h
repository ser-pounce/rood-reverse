/* Shared particle effect entry point. Include after particleSetup.h and
 * particleRender.h, or particleLineRender.h with VS_PARTICLE_UNTEXTURED defined. The
 * entry point is named by particleSetup.h. */

#include "src/SLUS_010.40/memory.h"
#include "src/BATTLE/BATTLE.PRG/battleEffect.h"
#include "scratch.h"

int VS_PARTICLE_DISPATCH_FUNCTION(func_800D4910_t* arg0, u_int arg1, int arg2)
{
    EffectDefinition* effect;
    int count;
    short largest;
    func_800FA098_arg1* scratch = VS_SCRATCH_AT(func_800FA098_arg1*, 0x1D0);
    func_800FA098_arg3* state = arg0->unk8;
    EffectInstance* instance = D_800F53BC;
    int alive = 1;

    switch (arg1) {
    case 1:
#ifdef VS_PARTICLE_UNTEXTURED
        state = vs_main_allocHeapR(sizeof *state - sizeof state->unk10);
#else
        state = vs_main_allocHeapR(sizeof *state);
#endif
        arg0->unk8 = state;
        state->unk1 = arg2 >> 8;
        state->unk0 = arg2;
        state->unkC = 0;
        state->unk8 = 0;
        effect = &D_800F569C->effectDefinitions->definitions[state->unk1];
        largest = effect->interval[1] < effect->interval[0] ? effect->interval[0]
                                                            : effect->interval[1];
        count = largest;

        if (count > 8) {
            count = 8;
        }

        state->unk4 = vs_main_allocHeapR(count * 32);
#ifndef VS_PARTICLE_UNTEXTURED
        func_800D6CCC((int*)&state->unk10);
        initTextureScript(&state->unk10, effect->textureAnimation, effect->textureScript);
#endif
        break;

    case 2:
        effect = &D_800F569C->effectDefinitions->definitions[state->unk1];
        scratch->flags = effect->flags;
        state->unk2 = func_800CFE1C(
            effect->interval, vs_battle_sampleCurve(effect->intervalCurve, state->unkC));

        if (state->unk2 > 8) {
            state->unk2 = 8;
        }

        if (state->unk8 <= 0) {
            VS_PARTICLE_ORIGIN_FUNCTION(effect, scratch, instance, state);
            VS_PARTICLE_TARGET_FUNCTION(effect, scratch, instance, state);
            /* forceRateMax[0] and forceRateMax[2] hold a render mode and reload interval.
             */
            state->unk8 = effect->forceRateMax[2];
        }

        --state->unk8;
        VS_PARTICLE_CONTROL_FUNCTION(effect, scratch, instance, state);
        VS_PARTICLE_RENDER_FUNCTION(effect, scratch, instance, state);
        ++state->unkC;

        if (state->unk0 != 0) {
            --state->unk0;

            if (state->unk0 == 0) {
                vs_main_freeHeapR(state->unk4);
                alive = 0;
            }
        }
        break;

    case 3:
        state->unk0 = 1;
        break;

    case 4:
        vs_main_freeHeapR(state->unk4);
        alive = 0;
        break;
    }

    return alive;
}

#undef VS_PARTICLE_ORIGIN_FUNCTION
#undef VS_PARTICLE_TARGET_FUNCTION
#undef VS_PARTICLE_CONTROL_FUNCTION
#undef VS_PARTICLE_RENDER_FUNCTION
#undef VS_PARTICLE_DISPATCH_FUNCTION
#undef VS_PARTICLE_UNTEXTURED
