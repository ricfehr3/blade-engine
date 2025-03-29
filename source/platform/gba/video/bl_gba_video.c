#include "bl_gba_video.h"
#include "bl_gba_video_consts.h"

#include "bl_queue.h"
#include "bl_video.h"

static const bl_GbaBankInfo _bank_infos[] = {
    {.cbb = BL_GBA_VIDEO_CBB_0, .sbb = BL_GBA_VIDEO_SBB_0, .bg = DCNT_BG0},
    {.cbb = BL_GBA_VIDEO_CBB_1, .sbb = BL_GBA_VIDEO_SBB_1, .bg = DCNT_BG1},
    {.cbb = BL_GBA_VIDEO_CBB_2, .sbb = BL_GBA_VIDEO_SBB_2, .bg = DCNT_BG2},
    {.cbb = BL_GBA_VIDEO_CBB_3, .sbb = BL_GBA_VIDEO_SBB_3, .bg = DCNT_BG3},
};

BL_DEFINE_TYPED_QUEUE(bl_GbaFillQueueEntry)
BL_MAKE_TYPED_QUEUE(_next_frame_fill_queue, BL_MAX_FILL_QUEUE_ENTRIES, bl_GbaFillQueueEntry);
BL_MAKE_TYPED_QUEUE(_fill_queue, BL_MAX_FILL_QUEUE_ENTRIES, bl_GbaFillQueueEntry);

static inline bl_bool _has_enough_se_indices(const bl_GbaVideoPlayer* p_videoPlayer);
static inline void _memcpy_se_row(bl_GbaVideoPlayer* p_videoPlayer, bl_u32 offset, bl_u32 len);

static bl_GbaVideoCharBank _video_char_bank_default(void);

static void _init_video_player(bl_VideoPlayer* p_video_player);
static void _play_video_frame(bl_VideoPlayer* p_video_player);

static void _init_vram_playback(bl_GbaVideoPlayer* p_videoPlayer);
static void _process_video_player_subframe(bl_GbaVideoPlayer* p_videoPlayer);

static void _fill_cbb(bl_GbaVideoPlayer* p_videoPlayer, bl_u32 cbb);
static void _iterate_cbb(bl_GbaVideoPlayer* p_videoPlayer);
static void _memcpy_se_frame(bl_GbaVideoPlayer* p_videoPlayer);
static void _process_video_player_frame(bl_GbaVideoPlayer* p_videoPlayer);
//static void _increment_queue_head(Queue* p_queue);
//static void _increment_queue_tail(Queue* p_queue);
//static void _enqueue(Queue* p_queue, FillQueueEntry entry);
//static FillQueueEntry _dequeue(Queue* p_queue);
static void _process_fill_queue();
static void _process_se_row(bl_GbaVideoPlayer* p_videoPlayer);
static void _fill_background_mirror_partial4x4(bl_GbaFillQueueEntry* p_entry);

static void _init_vram_playback(bl_GbaVideoPlayer* p_videoPlayer) {
	p_videoPlayer->videoCharBank = _video_char_bank_default();

	memset16(se_mem[BL_GBA_VIDEO_SBB_BASE], 0, BL_GBA_VIDEO_SBB_TOTAL_USAGE);
	memset16(tile_mem[BL_GBA_VIDEO_CBB_BASE], 0, BL_GBA_VIDEO_CBB_SIZE_BYTES >> 2);

	REG_DISPCNT= DCNT_MODE0;

	BL_QUEUE_RESET(_fill_queue);
	BL_QUEUE_RESET(_next_frame_fill_queue);

	REG_BG0CNT= BG_CBB(BL_GBA_VIDEO_CBB_0) | BG_SBB(BL_GBA_VIDEO_SBB_0) | BG_4BPP | BG_REG_32x32;
	REG_BG1CNT= BG_CBB(BL_GBA_VIDEO_CBB_1) | BG_SBB(BL_GBA_VIDEO_SBB_1) | BG_4BPP | BG_REG_32x32;
	REG_BG2CNT= BG_CBB(BL_GBA_VIDEO_CBB_2) | BG_SBB(BL_GBA_VIDEO_SBB_2) | BG_4BPP | BG_REG_32x32;
	REG_BG3CNT= BG_CBB(BL_GBA_VIDEO_CBB_3) | BG_SBB(BL_GBA_VIDEO_SBB_3) | BG_4BPP | BG_REG_32x32;

	_fill_cbb(p_videoPlayer, p_videoPlayer->videoCharBank.primaryBankInfo.cbb);
	_fill_cbb(p_videoPlayer, p_videoPlayer->videoCharBank.secondaryBankInfo.cbb);
	_fill_cbb(p_videoPlayer, p_videoPlayer->videoCharBank.inactiveBankInfo.cbb);

	memcpy16(pal_bg_mem, p_videoPlayer->videoData.palette.arr, p_videoPlayer->videoData.palette.info.len);
}

static void _process_video_player_subframe(bl_GbaVideoPlayer* p_player) {
	static bl_u32 subframe_tracker = 0;
	_process_fill_queue();

	if(++subframe_tracker % BL_GBA_VIDEO_FRAME_BLANKS == 0) {
		if(p_player->videoData.movieMap.info.itr >= p_player->videoData.movieMap.info.len) {
			//change_video_player_state(VIDEO_PLAYER_STATE_VIDEO_SELECTION);
			//change_video_player_state(VIDEO_PLAYER_STATE_VIDEO_PLAYBACK);
			return;
		}

		// Turn off all backgrounds
		REG_DISPCNT= DCNT_MODE0;
		memset16(se_mem[BL_GBA_VIDEO_SBB_BASE], 0, BL_GBA_VIDEO_SBB_TOTAL_USAGE);

		while(BL_QUEUE_HAS_DATA(_next_frame_fill_queue)) {
			bl_GbaFillQueueEntry entry;
            BL_DEQUEUE(&_next_frame_fill_queue, &entry, bl_GbaFillQueueEntry);
            BL_ENQUEUE(&_fill_queue, entry, bl_GbaFillQueueEntry);
		}

		_process_video_player_frame(p_player);
	}
}

static inline bl_bool _has_enough_se_indices(const bl_GbaVideoPlayer *p_videoPlayer) {
    return BL_ARRAY_AT_ITR(p_videoPlayer->videoData.seOffsets) -
        p_videoPlayer->videoData.seIndexTracker >= BL_GBA_VIDEO_SE_INDICES_PER_ROW;
}

static inline void _memcpy_se_row(bl_GbaVideoPlayer *p_videoPlayer, bl_u32 offset, bl_u32 len) {
	bl_u32 sbb = p_videoPlayer->videoCharBank.primaryBankInfo.sbb;
	bl_u32 se_row = p_videoPlayer->videoData.seRowTracker;

	memcpy16(
		&se_mat[sbb][se_row][offset],
		&BL_ARRAY_AT_ITR(p_videoPlayer->videoData.movieMap),
		len
	);

	p_videoPlayer->videoData.seIndexTracker += len;
	BL_ARRAY_ADD_ITR(p_videoPlayer->videoData.movieMap, len);
}

static bl_GbaVideoCharBank _video_char_bank_default(void) {
	bl_GbaVideoCharBank defaultVideoCharBank = {
	    .writeTracker = 0,
		.primaryBankInfo = _bank_infos[0],
		.secondaryBankInfo = _bank_infos[1],
		.inactiveBankInfo = _bank_infos[2],
    };

	return defaultVideoCharBank;
}

static void _fill_cbb(bl_GbaVideoPlayer* p_videoPlayer, bl_u32 cbb) {
	bl_GbaFillQueueEntry entry = {
		.tracker = 0,
		.cbb = cbb,
		.p_videoPlayer = p_videoPlayer
	};

    BL_ENQUEUE(&_fill_queue, entry, bl_GbaFillQueueEntry);
	for(int frame = 0; frame < BL_GBA_VIDEO_FILL_FRAMES; frame++) {
		_process_fill_queue();
	}
}


static void _iterate_cbb(bl_GbaVideoPlayer* p_videoPlayer) {
	bl_GbaBankInfo old_p_pair = p_videoPlayer->videoCharBank.primaryBankInfo;

	p_videoPlayer->videoCharBank.primaryBankInfo = p_videoPlayer->videoCharBank.secondaryBankInfo;
	p_videoPlayer->videoCharBank.secondaryBankInfo = p_videoPlayer->videoCharBank.inactiveBankInfo;
	p_videoPlayer->videoCharBank.inactiveBankInfo = old_p_pair;

	bl_GbaFillQueueEntry entry = {
		.tracker = 0,
		.cbb = p_videoPlayer->videoCharBank.inactiveBankInfo.cbb,
		.p_videoPlayer = p_videoPlayer
	};

    BL_ENQUEUE(&_next_frame_fill_queue, entry, bl_GbaFillQueueEntry);
}

static void _memcpy_se_frame(bl_GbaVideoPlayer* p_videoPlayer) {
	for(int i = 0; i < BL_GBA_VIDEO_TILES_VERT_NUM; i++) {
		REG_DISPCNT |= p_videoPlayer->videoCharBank.primaryBankInfo.bg;
		_process_se_row(p_videoPlayer);
	}
}

static void _process_video_player_frame(bl_GbaVideoPlayer* p_videoPlayer) {
	_memcpy_se_frame(p_videoPlayer);
}

static void _process_fill_queue() {
	if(BL_QUEUE_HAS_DATA(_fill_queue)) {
        // TODO: this could be wrong af
        bl_GbaFillQueueEntry entry;
        BL_QUEUE_PEEK(&_fill_queue, &entry, bl_GbaFillQueueEntry);
		_fill_background_mirror_partial4x4(&entry);
	}
}
static void _process_se_row(bl_GbaVideoPlayer* p_videoPlayer) {
	static u32 cbb_transition_count = 0;
	static const u32 max_cbb_transitions = 2;

	if(_has_enough_se_indices(p_videoPlayer)) {
		if(cbb_transition_count < max_cbb_transitions) {
			_memcpy_se_row(p_videoPlayer, 0, BL_GBA_VIDEO_SE_INDICES_PER_ROW);
		} else {
			bl_GbaBankInfo old_pair = p_videoPlayer->videoCharBank.primaryBankInfo;
			p_videoPlayer->videoCharBank.primaryBankInfo = _bank_infos[3];
			_memcpy_se_row(p_videoPlayer, 0, BL_GBA_VIDEO_SE_INDICES_PER_ROW);
			p_videoPlayer->videoCharBank.primaryBankInfo = old_pair;
		}
	} else {
		u32 partial_len = BL_ARRAY_AT_INC_ITR(p_videoPlayer->videoData.seOffsets) - p_videoPlayer->videoData.seIndexTracker;
		u32 remaining_len = BL_GBA_VIDEO_SE_INDICES_PER_ROW - partial_len;

		if(cbb_transition_count < max_cbb_transitions) {
			_memcpy_se_row(p_videoPlayer, 0, partial_len);
			_iterate_cbb(p_videoPlayer);
			cbb_transition_count++;
			if(cbb_transition_count == max_cbb_transitions) {
				REG_DISPCNT |= DCNT_BG3;

				u32 old_itr = p_videoPlayer->videoData.movieTiles.info.itr;

				bl_GbaFillQueueEntry entry = {
					.tracker = 0,
					.cbb = BL_GBA_VIDEO_CBB_3,
					.p_videoPlayer = p_videoPlayer
				};

				_fill_background_mirror_partial4x4(&entry);
				p_videoPlayer->videoData.movieTiles.info.itr = old_itr;
			}
		} else {
			bl_GbaBankInfo old_pair = p_videoPlayer->videoCharBank.primaryBankInfo;
			p_videoPlayer->videoCharBank.primaryBankInfo = _bank_infos[3];
			_memcpy_se_row(p_videoPlayer, 0, partial_len);
			p_videoPlayer->videoData.seIndexTracker = 0;
			p_videoPlayer->videoCharBank.primaryBankInfo = old_pair;
		}

		p_videoPlayer->videoData.seIndexTracker = 0;

		if(cbb_transition_count < max_cbb_transitions) {
			_memcpy_se_row(p_videoPlayer, partial_len, remaining_len);
		} else {
			bl_GbaBankInfo old_pair = p_videoPlayer->videoCharBank.primaryBankInfo;
			p_videoPlayer->videoCharBank.primaryBankInfo = _bank_infos[3];
			_memcpy_se_row(p_videoPlayer, partial_len, remaining_len);
			p_videoPlayer->videoCharBank.primaryBankInfo = old_pair;
		}
	}

	if(++p_videoPlayer->videoData.seRowTracker >= BL_GBA_VIDEO_TILES_VERT_NUM) {
		cbb_transition_count = 0;
		p_videoPlayer->videoData.seRowTracker = 0;
	}
}

static void _fill_background_mirror_partial4x4(bl_GbaFillQueueEntry* p_entry) {
	for(int i = 0; i < BL_GBA_VIDEO_TILES_PER_FRAME_BLANK; i++) {
		u32 tile_compressed_a = BL_ARRAY_AT_INC_ITR(p_entry->p_videoPlayer->videoData.movieTiles);
		u32 tile_compressed_b = BL_ARRAY_AT_INC_ITR(p_entry->p_videoPlayer->videoData.movieTiles);

		u8 val_h = tile_compressed_a & 0xf;
		u8 val_g = (tile_compressed_a >> 4) & 0xf;
		u8 val_f = (tile_compressed_a >> 8) & 0xf;
		u8 val_e = (tile_compressed_a >> 12) & 0xf;
		u8 val_d = (tile_compressed_a >> 16) & 0xf;
		u8 val_c = (tile_compressed_a >> 20) & 0xf;
		u8 val_b = (tile_compressed_a >> 24) & 0xf;
		u8 val_a = (tile_compressed_a >> 28) & 0xf;

		u8 val_p = tile_compressed_b & 0xf;
		u8 val_o = (tile_compressed_b >> 4) & 0xf;
		u8 val_n = (tile_compressed_b >> 8) & 0xf;
		u8 val_m = (tile_compressed_b >> 12) & 0xf;
		u8 val_l = (tile_compressed_b >> 16) & 0xf;
		u8 val_k = (tile_compressed_b >> 20) & 0xf;
		u8 val_j = (tile_compressed_b >> 24) & 0xf;
		u8 val_i = (tile_compressed_b >> 28) & 0xf;

		u32 index = (p_entry->tracker * BL_GBA_VIDEO_TILES_PER_FRAME_BLANK) + i;

		tile_mem[p_entry->cbb][index].data[0] =
			NIBBLE_28(val_e) | NIBBLE_24(val_e) | NIBBLE_20(val_f) | NIBBLE_16(val_f) | NIBBLE_12(val_g) | NIBBLE_08(val_g) | NIBBLE_04(val_h) | NIBBLE_00(val_h);
		tile_mem[p_entry->cbb][index].data[1] =
			NIBBLE_28(val_e) | NIBBLE_24(val_e) | NIBBLE_20(val_f) | NIBBLE_16(val_f) | NIBBLE_12(val_g) | NIBBLE_08(val_g) | NIBBLE_04(val_h) | NIBBLE_00(val_h);
		tile_mem[p_entry->cbb][index].data[2] =
			NIBBLE_28(val_a) | NIBBLE_24(val_a) | NIBBLE_20(val_b) | NIBBLE_16(val_b) | NIBBLE_12(val_c) | NIBBLE_08(val_c) | NIBBLE_04(val_d) | NIBBLE_00(val_d);
		tile_mem[p_entry->cbb][index].data[3] =
			NIBBLE_28(val_a) | NIBBLE_24(val_a) | NIBBLE_20(val_b) | NIBBLE_16(val_b) | NIBBLE_12(val_c) | NIBBLE_08(val_c) | NIBBLE_04(val_d) | NIBBLE_00(val_d);
		tile_mem[p_entry->cbb][index].data[4] =
			NIBBLE_28(val_m) | NIBBLE_24(val_m) | NIBBLE_20(val_n) | NIBBLE_16(val_n) | NIBBLE_12(val_o) | NIBBLE_08(val_o) | NIBBLE_04(val_p) | NIBBLE_00(val_p);
		tile_mem[p_entry->cbb][index].data[5] =
			NIBBLE_28(val_m) | NIBBLE_24(val_m) | NIBBLE_20(val_n) | NIBBLE_16(val_n) | NIBBLE_12(val_o) | NIBBLE_08(val_o) | NIBBLE_04(val_p) | NIBBLE_00(val_p);
		tile_mem[p_entry->cbb][index].data[6] =
			NIBBLE_28(val_i) | NIBBLE_24(val_i) | NIBBLE_20(val_j) | NIBBLE_16(val_j) | NIBBLE_12(val_k) | NIBBLE_08(val_k) | NIBBLE_04(val_l) | NIBBLE_00(val_l);
		tile_mem[p_entry->cbb][index].data[7] =
			NIBBLE_28(val_i) | NIBBLE_24(val_i) | NIBBLE_20(val_j) | NIBBLE_16(val_j) | NIBBLE_12(val_k) | NIBBLE_08(val_k) | NIBBLE_04(val_l) | NIBBLE_00(val_l);
	}

	if(++p_entry->tracker == BL_GBA_VIDEO_FILL_FRAMES) {
        BL_QUEUE_INCREMENT_TAIL(_fill_queue);
		//_increment_queue_tail(&_fill_queue);
	}
}

bl_GbaVideoPlayer _gba_video_player = {0};
bl_VideoPlayer _video_player = {0};

static void _init_video_player(bl_VideoPlayer* p_video_player) {
    bl_GbaVideoPlayer* p_gba_video_player = (bl_GbaVideoPlayer*)p_video_player->p_platform_data;
    _init_vram_playback(p_gba_video_player);
}

static void _play_video_frame(bl_VideoPlayer* p_video_player) {
    bl_GbaVideoPlayer* p_gba_video_player = (bl_GbaVideoPlayer*)p_video_player->p_platform_data;
    _process_video_player_subframe(p_gba_video_player);
}

bl_VideoPlayer* bl_gba_video_player_create(void) {
    _video_player.init = _init_video_player;
    _video_player.play_frame = _play_video_frame;
    _video_player.p_platform_data = &_gba_video_player;

    return &_video_player;
}

void bl_gba_video_player_destroy(bl_VideoPlayer* p_video_player) {
    (void)p_video_player;
}
