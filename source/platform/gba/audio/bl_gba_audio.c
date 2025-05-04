#include "bl_gba_image.h"
#include "bl_gba.h"

#include "tonc_core.h"
#include "tonc_irq.h"

#include "tonc_memdef.h"
#include "tonc_memmap.h"

#define CLOCK_RATE 16777216
#define TIMER_MAX 65536 // max of u16

static void _set_song(bl_AudioPlayer* p_audio_player, bl_AudioData audio_data);

static void _init_audio(bl_AudioPlayer* p_audio_player);
static void _play_audio(bl_AudioPlayer* p_audio_player);
static void _stop_audio(bl_AudioPlayer* p_audio_player);

static void _play_simple_noise(bl_AudioPlayer* p_audio_player);

static void _song_tracker_isr(void);

// just one, one song rn.
bl_GbaAudioData _gba_audio_data = {0};
bl_AudioPlayer _audio_player = {0};

static void _set_song(bl_AudioPlayer* p_audio_player, bl_AudioData audio_data) {
    bl_GbaAudioData* ptr = (bl_GbaAudioData*)p_audio_player->p_platform_data;
    ptr->data = audio_data;
}

static void _init_audio(bl_AudioPlayer* p_audio_player) {
    _gba_audio_data.offset = 0;
    _gba_audio_data.data.arr = BL_NULL;
    _gba_audio_data.data.info.len = 0;

    p_audio_player->p_platform_data = (void*)&_gba_audio_data;

	REG_SNDSTAT = SSTAT_ENABLE;

	REG_SNDDMGCNT = SDMG_BUILD_LR(SDMG_SQR1, 7);

    REG_SNDDSCNT =
        SDS_A100   |     // Direct Sound A volume 100%
        SDS_AL     |     // Output to left speaker
        SDS_AR     |     // Output to right speaker
        SDS_ATMR0  |     // Use Timer 0
        SDS_ARESET |     // Reset FIFO
        SDS_DMG100;      // buzz buzz

	REG_SND1SWEEP= SSW_OFF;

	REG_SND1CNT= SSQR_ENV_BUILD(10, 14, 10) | SSQR_DUTY1_2;
	REG_SND1FREQ= 0;

    REG_TM0CNT = 0;  // Stop Tier 0
    REG_TM0D = (TIMER_MAX - (CLOCK_RATE / p_audio_player->bitrate));  // Timer reload value
    REG_TM0CNT = TM_FREQ_1 | TM_ENABLE;  // Set frequency and enable
}

static void _play_audio(bl_AudioPlayer* p_audio_player) {
    // Set up DMA1 for Direct Sound A
    REG_DMA1SAD = (u32)((bl_GbaAudioData*)(p_audio_player->p_platform_data))->data.arr;      // Source address
    REG_DMA1DAD = (u32)&REG_FIFO_A;       // Destination address (FIFO A)
    REG_DMA1CNT =
        4              |
        DMA_DST_FIXED  |      // Fixed destination address
        DMA_SRC_INC    |      // Increment source address
        DMA_REPEAT     |      // Repeat DMA
        DMA_32         |      // 32-bit data transfer
        DMA_AT_SPECIAL |      // FIFO DMA mode
        DMA_ENABLE;           // Enable DMA1

	irq_add(II_TIMER0, _song_tracker_isr);
	irq_enable(II_TIMER0);
}

static void _stop_audio(bl_AudioPlayer* p_audio_player) {
    REG_DMA1CNT = 0;
	irq_disable(II_TIMER0);
}

static void _song_tracker_isr(void) {
    _gba_audio_data.offset++;
    if(_gba_audio_data.offset >= _gba_audio_data.data.info.len) {
        _gba_audio_data.offset = 0;
        REG_DMA1CNT = 0;
        REG_DMA1CNT =
            4              |
            DMA_DST_FIXED  |       // Fixed destination address
            DMA_SRC_INC    |       // Increment source address
            DMA_REPEAT     |       // Repeat DMA
            DMA_32         |       // 32-bit data transfer
            DMA_AT_SPECIAL |       // FIFO DMA mode
            DMA_ENABLE;            // Enable DMA1
    }
}

static void _play_simple_noise(bl_AudioPlayer* p_audio_player) {
    REG_SND1FREQ = SFREQ_RESET | SND_RATE(NOTE_A, 1);
}

bl_AudioPlayer* bl_gba_audio_player_create(void) {
    _gba_audio_data.offset = 0;
    _gba_audio_data.data.arr = BL_NULL;
    _gba_audio_data.data.info.len = 0;

    _audio_player.p_platform_data = (void*)&_gba_audio_data;

    _audio_player.set_song = _set_song;

    _audio_player.init = _init_audio;
    _audio_player.play = _play_audio;
    _audio_player.stop = _stop_audio;

    _audio_player.play_simple_noise = _play_simple_noise;

    _audio_player.bitrate = 16000;

    return &_audio_player;
}

void bl_gba_audio_player_destroy(bl_AudioPlayer* p_audio_player) {
    p_audio_player->stop(p_audio_player);
}
