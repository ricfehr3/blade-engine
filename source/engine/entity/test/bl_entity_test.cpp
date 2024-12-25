#include "gtest/gtest.h"

extern "C" {
    #include "bl_custom_events.h"
    #include "bl_entity.h"
    #include "bl_event.h"
}

static bl_u32 _init_test_val = 0;
static bl_u32 _update_test_val = 0;
static bl_u32 _destroy_test_val = 0;
static bl_u32 _event_test_val = 0;

static void _entity_event_handler(const bl_Event* p_event) {
    _event_test_val = p_event->param1.integer;
}

static void _init_cb(bl_Entity* entity) {
    _init_test_val = 1;

    bl_register_event_handler(BL_EVENT_TYPE_TEST_ENTITY_ALERT, _entity_event_handler);
}

static void _frame_update_cb(bl_Entity* entity) {
    _update_test_val = 1;
}

static void _destroy_cb(bl_Entity* entity) {
    _destroy_test_val = 1;
}

static bl_EntityCallbackInfo _unit_test_callback_info = {
    .init_cb = _init_cb,
    .frame_update_cb = _frame_update_cb,
    .destroy_cb = _destroy_cb,
};

bl_EntityCallbackInfoPtr get_unit_test_entity_cb_info(void) {
    return &_unit_test_callback_info;
}

TEST(BlEntityTest, bl_TestEntityLifecycle) {
    bl_init_entities();
    bl_bool loaded = bl_load_entity(get_unit_test_entity_cb_info());
    EXPECT_EQ(loaded, bl_true);
    EXPECT_EQ(_init_test_val, 1);

    bl_entity_frame();
    EXPECT_EQ(_update_test_val, 1);

    bl_unload_entities();
    EXPECT_EQ(_destroy_test_val, 1);
}

TEST(BlEntityTest, bl_TestEntityCustomEvent) {
    bl_init_events();
    bl_init_entities();
    bl_bool loaded = bl_load_entity(get_unit_test_entity_cb_info());
    EXPECT_EQ(loaded, bl_true);
    EXPECT_EQ(_init_test_val, 1);

    const bl_u32 test_val = 3;

    bl_Event event = {
        .param1 = test_val,
        .type = BL_EVENT_TYPE_TEST_ENTITY_ALERT,
    };

    bl_push_event(event);

    bl_dispatch_events();

    EXPECT_EQ(_event_test_val, test_val);
}

TEST(BlEntityTest, bl_TestEntitySafety) {
    bl_init_entities();
    bl_bool loaded;
    for(int i = 0; i < BL_MAX_ACTIVE_ENTITIES; i++) {
        loaded = bl_load_entity(get_unit_test_entity_cb_info());
        EXPECT_EQ(loaded, bl_true);
    }

    loaded = bl_load_entity(get_unit_test_entity_cb_info());
    EXPECT_EQ(loaded, bl_false);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
