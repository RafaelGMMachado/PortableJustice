/* Hypothesis: wrapper. */
#include "../include/function_names.h"
extern void audio_movie_open(const char *name);

void menu_audio_play(const char *name)
{
    audio_movie_open(name);
}
