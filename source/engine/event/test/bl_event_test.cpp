#include <iostream>
#include <cstring>
#include "gtest/gtest.h"

extern "C" {
    #include "bl_custom_events.h"
    #include "bl_event.h"
}

static const bl_u32 _modified_value = 69;

static bl_u32 _value_to_modify = 0;

static bl_u32 _multi_handler_array[BL_MAX_EVENT_HANDLERS] = {0};
static bl_u32 _multi_handler_tracker = 0;

static void _test_clean_env() {
    bl_init_events();
    _value_to_modify = 0;
    _multi_handler_tracker = 0;
    ::memset(_multi_handler_array, 0, sizeof(_multi_handler_array));
}

static void _test_event_handler_modify_value(const bl_Event* p_event) {
    _value_to_modify = _modified_value;
}

static void _test_multi_handler(const bl_Event* p_event) {
    _multi_handler_array[_multi_handler_tracker++] = p_event->param1.integer;
}

TEST(BlEventTest, bl_TestSimpleStandardEvent) {
    _test_clean_env();

    bl_Event event = {
        .type = BL_EVENT_TYPE_EMPTY,
    };

    bl_register_event_handler(BL_EVENT_TYPE_EMPTY, _test_event_handler_modify_value);

    bl_push_event(event);

    EXPECT_EQ(_value_to_modify, 0);
    bl_dispatch_events();
    EXPECT_EQ(_value_to_modify, _modified_value);
}

TEST(BlEventTest, bl_TestSimpleCustomEvent) {
    _test_clean_env();

    bl_Event event = {
        .type = BL_EVENT_TYPE_TEST,
    };

    bl_register_event_handler(BL_EVENT_TYPE_TEST, _test_event_handler_modify_value);

    bl_push_event(event);

    EXPECT_EQ(_value_to_modify, 0);
    bl_dispatch_events();
    EXPECT_EQ(_value_to_modify, _modified_value);
}

TEST(BlEventTest, bl_TestMultipleHandlers) {
    _test_clean_env();

    bl_Event event = {
        .param1 = _modified_value,
        .type = BL_EVENT_TYPE_TEST,
    };

    bl_Event event_2 = {
        .param1 = _modified_value,
        .type = BL_EVENT_TYPE_TEST_2,
    };

    for(int i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
        bl_register_event_handler(
            BL_EVENT_TYPE_TEST,
            _test_multi_handler
        );
    }

    bl_register_event_handler(
        BL_EVENT_TYPE_TEST_2,
        _test_multi_handler
    );

    bl_push_event(event);
    bl_push_event(event_2);

    //for(int i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
    for(int i = 0; i < 2; i++) {
        EXPECT_EQ(_multi_handler_array[i], 0);
    }

    bl_dispatch_events();

    //for(int i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
    for(int i = 0; i < 2; i++) {
        EXPECT_EQ(_multi_handler_array[i], _modified_value);
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
