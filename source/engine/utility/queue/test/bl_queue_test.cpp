#include "gtest/gtest.h"

extern "C" {
    #include "bl_queue.h"
}

BL_DEFINE_TYPED_QUEUE(bl_s32)

typedef struct {
    bl_u32 a[64];
} _tmp;
BL_DEFINE_TYPED_QUEUE(_tmp)

// Test for the add function
TEST(BlQueueTest, BlQueueMake) {
    BL_MAKE_TYPED_QUEUE(queue, 4, bl_s32);

    EXPECT_EQ(queue.len, 4);
    EXPECT_EQ(queue.head, 0);
    EXPECT_EQ(queue.tail, 0);
}

TEST(BlQueueTest, bl_QueueEmpty) {
    BL_MAKE_TYPED_QUEUE(queue, 4, bl_s32);

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), true);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), false);

    bl_s32 val = 3;
    BL_ENQUEUE(&queue, val, bl_s32);

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), false);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), false);
}

TEST(BlQueueTest, bl_QueueFull) {
    BL_MAKE_TYPED_QUEUE(queue, 4, bl_s32);

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), true);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), false);

    bl_s32 val = 3;
    for(int i = 0; i < 4; i++) {
        BL_ENQUEUE(&queue, val, bl_s32);
    }

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), false);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), true);
}

TEST(BlQueueTest, bl_QueueFullDequeue) {
    BL_MAKE_TYPED_QUEUE(queue, 4, bl_s32);

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), true);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), false);

    bl_s32 val = 3;
    for(int i = 0; i < 6; i++) {
        BL_ENQUEUE(&queue, val, bl_s32);
        std::cout << "i: " << i << ", tail: " << queue.tail << ", head: " << queue.head << std::endl;
    }

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), false);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), true);

    for(int i = 0; i < 6; i++) {
        BL_DEQUEUE(&queue, &val, bl_s32);
        std::cout << "i: " << i << ", tail: " << queue.tail << ", head: " << queue.head << std::endl;
    }

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), true);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), false);
    std::cout << "tail: " << queue.tail << ", head: " << queue.head << std::endl;

    for(int i = 0; i < 6; i++) {
        BL_ENQUEUE(&queue, val, bl_s32);
        std::cout << "i: " << i << ", tail: " << queue.tail << ", head: " << queue.head << std::endl;
    }

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), false);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), true);

    for(int i = 0; i < 6; i++) {
        BL_DEQUEUE(&queue, &val, bl_s32);
        std::cout << "i: " << i << ", tail: " << queue.tail << ", head: " << queue.head << std::endl;
    }

    EXPECT_EQ(BL_QUEUE_EMPTY(&queue, bl_s32), true);
    EXPECT_EQ(BL_QUEUE_FULL(&queue, bl_s32), false);
    std::cout << "tail: " << queue.tail << ", head: " << queue.head << std::endl;
}

TEST(BlQueueTest, bl_QueueEnqueueDequeue) {
    BL_MAKE_TYPED_QUEUE(queue, 4, bl_s32);

    bl_s32 peek_val;
    bool peekable = BL_QUEUE_PEEK(&queue, &peek_val, bl_s32);
    EXPECT_EQ(peekable, bl_false);

    bl_s32 enqueue_val = 69;
    BL_ENQUEUE(&queue, enqueue_val, bl_s32);
    EXPECT_EQ(queue.head, 0);
    EXPECT_EQ(queue.tail, 1);
    peekable = BL_QUEUE_PEEK(&queue, &peek_val, bl_s32);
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
    _tmp s = {0};
    _tmp p = {0};
    s.a[63] = 3;
    BL_MAKE_TYPED_QUEUE(queue, 4, _tmp);
    BL_ENQUEUE(&queue, s, _tmp);
    bl_bool works = BL_DEQUEUE(&queue, &p, _tmp);
    EXPECT_EQ(works, bl_true);
    EXPECT_EQ(p.a[63], 3);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
