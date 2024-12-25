#include <iostream>
#include "gtest/gtest.h"

extern "C" {
    #include "bl_custom_events.h"
    #include "bl_event.h"
}

static const bl_u32 _modified_value = 69;

static bl_u32 _value_to_modify = 0;
static void _test_clean_env() {
    _value_to_modify = 0;
}

static void _test_event_handler(bl_Event* p_event) {
    _value_to_modify = _modified_value;
}

TEST(BlEventTest, bl_TestSimpleStandardEvent) {
    _test_clean_env();

    bl_Event event = {
        .type = BL_EVENT_TYPE_EMPTY,
    };

    bl_register_event_handler(BL_EVENT_TYPE_EMPTY, _test_event_handler);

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

    bl_register_event_handler(BL_EVENT_TYPE_TEST, _test_event_handler);

    bl_push_event(event);

    EXPECT_EQ(_value_to_modify, 0);
    bl_dispatch_events();
    EXPECT_EQ(_value_to_modify, _modified_value);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
