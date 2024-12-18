#include "gtest/gtest.h"

extern "C" {
    #include "bl_queue.h"
}

// Test for the add function
TEST(BlQueueTest, BlQueueMake) {
    bl_s32 len = 4;
    bl_s32 array[4] = {};
    BLQueue queue = bl_default_s32_queue(array, len);

    EXPECT_EQ(queue.size, sizeof(bl_s32));
    EXPECT_EQ(queue.len, 4);
    EXPECT_EQ(queue.head, 0);
    EXPECT_EQ(queue.tail, 0);
}

TEST(BlQueueTest, BLQueueEmpty) {
    bl_s32 len = 4;
    bl_s32 array[4] = {};
    BLQueue queue = bl_default_s32_queue(array, len);

    EXPECT_EQ(bl_queue_is_empty(&queue), true);

    bl_s32 val = 3;
    bl_enqueue(&queue, &val);

    EXPECT_EQ(bl_queue_is_empty(&queue), false);
}

TEST(BlQueueTest, BLQueueFull) {
    bl_s32 len = 4;
    bl_s32 array[4] = {};
    BLQueue queue = bl_default_s32_queue(array, len);

    EXPECT_EQ(bl_queue_is_empty(&queue), true);
    EXPECT_EQ(bl_queue_is_full(&queue), false);

    bl_s32 val = 3;
    for(int i = 0; i < len; i++) {
        bl_enqueue(&queue, &val);
    }

    EXPECT_EQ(bl_queue_is_empty(&queue), false);
    EXPECT_EQ(bl_queue_is_full(&queue), true);
}

TEST(BlQueueTest, BLQueueEnqueueDequeue) {
    bl_s32 len = 4;
    bl_s32 array[4] = {};
    BLQueue queue = bl_default_s32_queue(array, len);

    bl_s32 peek_val;
    bool peekable = bl_peek(&queue, &peek_val);
    EXPECT_EQ(peekable, bl_false);

    bl_s32 enqueue_val = 69;
    bl_enqueue(&queue, &enqueue_val);
    EXPECT_EQ(queue.head, 0);
    EXPECT_EQ(queue.tail, 1);
    peekable = bl_peek(&queue, &peek_val);
    EXPECT_EQ(peek_val, enqueue_val);
    EXPECT_EQ(queue.head, 0);
    EXPECT_EQ(queue.tail, 1);
    bl_s32 dequeue_val = bl_dequeue(&queue, bl_s32);
    EXPECT_EQ(queue.head, 1);
    EXPECT_EQ(queue.tail, 1);
    EXPECT_EQ(dequeue_val, enqueue_val);
}


int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
