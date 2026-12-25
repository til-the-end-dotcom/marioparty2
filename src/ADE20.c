/* libultra: audio/synsetpriority.c. */
#include "common.h"

#include "PR/n_libaudio.h"

// Libultra alSynSetPriority: sets a voice's priority.
void alSynSetPriority(ALSynth *synth, ALVoice *voice, s16 priority) {
    ((N_ALVoice *)voice)->priority = priority;
}
