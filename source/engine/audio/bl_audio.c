#include "sound.h"

#include "tonc_core.h"
#include "tonc_irq.h"

#include "tonc_memdef.h"
#include "tonc_memmap.h"

#define SAMPLE_RATE 8000
#define CLOCK_RATE 16777216
#define TIMER_MAX 65536 // max of u16

static void song_tracker_isr(void);
static u32 _selected_song_len = 0;
static u32 _song_offset = 0;

static void play_noise(void) {
    REG_SND1FREQ = SFREQ_RESET | SND_RATE(NOTE_D, 0);
}

void stop_sound(void) {
    REG_DMA1CNT = 0;
}

void initialize_sound(void) {
	REG_SNDSTAT = SSTAT_ENABLE;

	REG_SNDDMGCNT = SDMG_BUILD_LR(SDMG_SQR1, 7);

    REG_SNDDSCNT =
        SDS_A100 |     // Direct Sound A volume 100%
        SDS_AL |         // Output to left speaker
        SDS_AR |        // Output to right speaker
        SDS_ATMR0 |       // Use Timer 0
        SDS_ARESET |         // Reset FIFO
        SDS_DMG100;     // buzz buzz

	REG_SND1SWEEP= SSW_OFF;

	REG_SND1CNT= SSQR_ENV_BUILD(10, 14, 10) | SSQR_DUTY1_2;
	REG_SND1FREQ= 0;

    REG_TM0CNT = 0;  // Stop Tier 0
    REG_TM0D = (TIMER_MAX - (CLOCK_RATE / SAMPLE_RATE));  // Timer reload value
    REG_TM0CNT = TM_FREQ_1 | TM_ENABLE;  // Set frequency and enable

    // Set up DMA1 for Direct Sound A
    REG_DMA1SAD = (u32)current_song_data;      // Source address
    REG_DMA1DAD = (u32)&REG_FIFO_A;       // Destination address (FIFO A)
    REG_DMA1CNT =
        4 |
        DMA_DST_FIXED  |      // Fixed destination address
        DMA_SRC_INC    |      // Increment source address
        DMA_REPEAT     |      // Repeat DMA
        DMA_32         |      // 32-bit data transfer
        DMA_AT_SPECIAL |      // FIFO DMA mode
        DMA_ENABLE;           // Enable DMA1

	irq_add(II_TIMER0, song_tracker_isr);
	irq_enable(II_TIMER0);
}

static void song_tracker_isr(void) {
    _song_offset++;
    if(_song_offset >= _selected_song_len) {
        _song_offset = 0;
        REG_DMA1CNT = 0;
        REG_DMA1CNT =
            4 |
            DMA_DST_FIXED |       // Fixed destination address
            DMA_SRC_INC |         // Increment source address
            DMA_REPEAT |          // Repeat DMA
            DMA_32 |               // 32-bit data transfer
            DMA_AT_SPECIAL |         // FIFO DMA mode
            DMA_ENABLE;           // Enable DMA1
    }
}
