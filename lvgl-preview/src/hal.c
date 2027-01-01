/**
 * @file hal.c
 */

#include "hal.h"

#if LV_USE_WINDOWS

lv_display_t * hal_init(int32_t hor_res, int32_t ver_res)
{
    lv_display_t * disp = lv_windows_create_display(
                              L"LVGL Simulator", hor_res, ver_res,
                              100,    /*Zoom level: 100 = 100%*/
                              false,  /*allow_dpi_override*/
                              false); /*simulator_mode*/

    /* The window thread is running now, so take the lock only here */
    lv_lock();

    /* Keyboard and encoder-like input (Tab, arrows, Enter) navigate this group */
    lv_group_t * group = lv_group_create();
    lv_group_set_default(group);

    lv_windows_acquire_pointer_indev(disp);

    lv_indev_t * keypad = lv_windows_acquire_keypad_indev(disp);
    lv_indev_set_group(keypad, group);

    lv_indev_t * encoder = lv_windows_acquire_encoder_indev(disp);
    lv_indev_set_group(encoder, group);

    lv_unlock();

    return disp;
}

#elif LV_USE_SDL

#include LV_SDL_INCLUDE_PATH
#include <stdlib.h>

lv_display_t * hal_init(int32_t hor_res, int32_t ver_res)
{
    lv_display_t * disp = lv_sdl_window_create(hor_res, ver_res);
    if(disp && getenv("GOOSEPIP_DEMO")) {
        lv_sdl_window_set_title(disp, "GoosePIP");
        lv_sdl_window_set_zoom(disp, 2.0f);
    }

    /* Keyboard and encoder-like input (Tab, arrows, Enter) navigate this group */
    lv_group_t * group = lv_group_create();
    lv_group_set_default(group);

    lv_sdl_mouse_create();

    lv_indev_t * mousewheel = lv_sdl_mousewheel_create();
    lv_indev_set_group(mousewheel, group);

    lv_indev_t * keyboard = lv_sdl_keyboard_create();
    lv_indev_set_group(keyboard, group);

    return disp;
}

void hal_preview_volume(int percent)
{
    enum { SAMPLE_RATE = 24000, TONE_HZ = 600, TONE_MS = 140, FADE_MS = 10 };
    static SDL_AudioDeviceID device;

    if(percent == 0) {
        if(device) SDL_ClearQueuedAudio(device);
        return;
    }
    if(!device) {
        if(SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) return;
        SDL_AudioSpec spec = {0};
        spec.freq = SAMPLE_RATE;
        spec.format = AUDIO_S16SYS;
        spec.channels = 1;
        spec.samples = 512;
        device = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);
        if(!device) return;
    }

    enum { SAMPLE_COUNT = SAMPLE_RATE * TONE_MS / 1000, FADE_COUNT = SAMPLE_RATE * FADE_MS / 1000 };
    int16_t samples[SAMPLE_COUNT];
    const int half_wave = SAMPLE_RATE / (2 * TONE_HZ);
    for(int i = 0; i < SAMPLE_COUNT; ++i) {
        int step = i % (2 * half_wave);
        int wave = step < half_wave ? step : 2 * half_wave - step;
        int fade = LV_MIN(FADE_COUNT, LV_MIN(i, SAMPLE_COUNT - 1 - i));
        samples[i] = (2 * wave - half_wave) * 70 * percent * fade / (100 * FADE_COUNT);
    }

    SDL_ClearQueuedAudio(device);
    SDL_QueueAudio(device, samples, sizeof(samples));
    SDL_PauseAudioDevice(device, 0);
}

#else
#error "Enable a display driver: LV_USE_SDL or LV_USE_WINDOWS (see configs/)"
#endif
