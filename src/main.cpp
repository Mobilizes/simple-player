#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "opus/opusfile.h"

SDL_Window * window = NULL;
SDL_Renderer * renderer = NULL;
SDL_AudioStream * stream = NULL;
int current_sine_sample = 0;

SDL_AppResult SDL_AppInit(void ** appstate, int argc, char ** argv)
{
  SDL_AudioSpec spec;

  if (!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_AUDIO | SDL_INIT_VIDEO)) {
    SDL_Log("Failed to initialize SDL! %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  };

  if (!SDL_CreateWindowAndRenderer(
        "audio-player", 640, 480, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
    SDL_Log("Failed to create window or renderer! %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  spec.channels = 1;
  spec.format = SDL_AUDIO_F32;
  spec.freq = 8000;
  stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
  if (!stream) {
    SDL_Log("Failed to create audio stream! %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  SDL_ResumeAudioStreamDevice(stream);

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void * appstate, SDL_Event * event)
{
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void * appstate)
{
  const int minimum_audio = (8000 * sizeof(float)) / 2;
  if (SDL_GetAudioStreamQueued(stream) < minimum_audio) {
    static float samples[512];

    for (int i = 0; i < SDL_arraysize(samples); i++) {
      const int freq = 440;
      const float phase = current_sine_sample * freq / 8000.0f;
      samples[i] = SDL_sinf(phase * 2 * SDL_PI_F);
      current_sine_sample++;
    }

    current_sine_sample %= 8000;

    SDL_PutAudioStreamData(stream, samples, sizeof(samples));
  }

  SDL_RenderClear(renderer);
  SDL_RenderPresent(renderer);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void * appstate, SDL_AppResult result) {}
