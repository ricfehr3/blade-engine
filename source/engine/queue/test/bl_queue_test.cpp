#include "gtest/gtest.h"

extern "C" {
    #include "bl_queue.h"
}

// Test for the add function
TEST(BlQueueTest, BlQueueMake) {
    BL_MAKE_STATIC_QUEUE(queue, bl_s32, 4);

    EXPECT_EQ(queue.size, sizeof(bl_s32));
    EXPECT_EQ(queue.len, 4);
    EXPECT_EQ(queue.head, 0);
    EXPECT_EQ(queue.tail, 0);
}

TEST(BlQueueTest, bl_QueueEmpty) {
    BL_MAKE_STATIC_QUEUE(queue, bl_s32, 4);

    EXPECT_EQ(bl_queue_is_empty(&queue), true);

    bl_s32 val = 3;
    BL_ENQUEUE(&queue, &val);

    EXPECT_EQ(bl_queue_is_empty(&queue), false);
}

TEST(BlQueueTest, bl_QueueFull) {
    BL_MAKE_STATIC_QUEUE(queue, bl_s32, 4);

    EXPECT_EQ(bl_queue_is_empty(&queue), true);
    EXPECT_EQ(bl_queue_is_full(&queue), false);

    bl_s32 val = 3;
    for(int i = 0; i < 4; i++) {
        BL_ENQUEUE(&queue, &val);
    }

    EXPECT_EQ(bl_queue_is_empty(&queue), false);
    EXPECT_EQ(bl_queue_is_full(&queue), true);
}

TEST(BlQueueTest, bl_QueueFullDequeue) {
    BL_MAKE_STATIC_QUEUE(queue, bl_s32, 4);

    EXPECT_EQ(bl_queue_is_empty(&queue), true);
    EXPECT_EQ(bl_queue_is_full(&queue), false);

    bl_s32 val = 3;
    for(int i = 0; i < 6; i++) {
        BL_ENQUEUE(&queue, &val);
        std::cout << "i: " << i << ", tail: " << queue.tail << ", head: " << queue.head << std::endl;
    }

    EXPECT_EQ(bl_queue_is_empty(&queue), false);
    EXPECT_EQ(bl_queue_is_full(&queue), true);

    for(int i = 0; i < 6; i++) {
        BL_DEQUEUE(&queue, &val, bl_s32);
        std::cout << "i: " << i << ", tail: " << queue.tail << ", head: " << queue.head << std::endl;
    }

    EXPECT_EQ(bl_queue_is_empty(&queue), true);
    EXPECT_EQ(bl_queue_is_full(&queue), false);
    std::cout << "tail: " << queue.tail << ", head: " << queue.head << std::endl;

    for(int i = 0; i < 6; i++) {
        BL_ENQUEUE(&queue, &val);
        std::cout << "i: " << i << ", tail: " << queue.tail << ", head: " << queue.head << std::endl;
    }

    EXPECT_EQ(bl_queue_is_empty(&queue), false);
    EXPECT_EQ(bl_queue_is_full(&queue), true);

    for(int i = 0; i < 6; i++) {
        BL_DEQUEUE(&queue, &val, bl_s32);
        std::cout << "i: " << i << ", tail: " << queue.tail << ", head: " << queue.head << std::endl;
    }

    EXPECT_EQ(bl_queue_is_empty(&queue), true);
    EXPECT_EQ(bl_queue_is_full(&queue), false);
    std::cout << "tail: " << queue.tail << ", head: " << queue.head << std::endl;
}

TEST(BlQueueTest, bl_QueueEnqueueDequeue) {
    BL_MAKE_STATIC_QUEUE(queue, bl_s32, 4);

    bl_s32 peek_val;
    bool peekable = bl_peek(&queue, &peek_val);
    EXPECT_EQ(peekable, bl_false);

    bl_s32 enqueue_val = 69;
    BL_ENQUEUE(&queue, &enqueue_val);
    EXPECT_EQ(queue.head, 0);
    EXPECT_EQ(queue.tail, 1);
    peekable = bl_peek(&queue, &peek_val);
    EXPECT_EQ(peek_val, enqueue_val);
    EXPECT_EQ(queue.head, 0);
    EXPECT_EQ(queue.tail, 1);
    bl_s32 dequeue_val;
    bl_bool works = BL_DEQUEUE(&queue, &dequeue_val, bl_s32);
    EXPECT_EQ(works, bl_true);
    EXPECT_EQ(queue.head, 1);
    EXPECT_EQ(queue.tail, 1);
    EXPECT_EQ(dequeue_val, enqueue_val);
    works = BL_DEQUEUE(&queue, &dequeue_val, bl_s32);
    EXPECT_EQ(works, bl_false);
}

TEST(BlQueueTest, bl_QueueStruct) {
    struct _tmp {
        bl_u32 a[64];
    };
    struct _tmp s = {0};
    struct _tmp p = {0};
    s.a[63] = 3;
    BL_MAKE_STATIC_QUEUE(queue, struct _tmp, 4);
    BL_ENQUEUE(&queue, &s);
    bl_bool works = BL_DEQUEUE(&queue, &p, struct _tmp);
    EXPECT_EQ(works, bl_true);
    EXPECT_EQ(p.a[63], 3);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
