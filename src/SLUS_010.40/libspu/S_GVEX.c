#include "libspuInternal.h"

void SpuGetVoiceEnvelope(int vNum, short* envx)
{
    *envx = (&_spu_RXX->rxx.voice[vNum])->volumex;
}
