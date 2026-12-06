#include <gtest/gtest.h>

#include "../DRG.h"

namespace {

struct TrackedValue {
    static inline int live_instances = 0;

    TrackedValue() {
        ++live_instances;
    }

    TrackedValue(const TrackedValue &) {
        ++live_instances;
    }

    ~TrackedValue() {
        --live_instances;
    }
};

TEST(DRGDestructorTest, DestroysEmptyList) {
    const int initial_instances = TrackedValue::live_instances;

    { DRG<TrackedValue, TrackedValue> list; }

    EXPECT_EQ(TrackedValue::live_instances, initial_instances);
}

TEST(DRGDestructorTest, DestroysSingleNodeAndItsValues) {
    TrackedValue key;
    TrackedValue info;
    const int initial_instances = TrackedValue::live_instances;

    {
        DRG<TrackedValue, TrackedValue> list;
        list.insert(list.end(), key, info);
        EXPECT_EQ(TrackedValue::live_instances, initial_instances + 2);
    }

    EXPECT_EQ(TrackedValue::live_instances, initial_instances);
}

TEST(DRGDestructorTest, DestroysAllNodesAndTheirValues) {
    TrackedValue key;
    TrackedValue info;
    const int initial_instances = TrackedValue::live_instances;

    {
        DRG<TrackedValue, TrackedValue> list;
        list.insert(list.end(), key, info);
        list.insert(list.end(), key, info);
        list.insert(list.end(), key, info);
        EXPECT_EQ(TrackedValue::live_instances, initial_instances + 6);
    }

    EXPECT_EQ(TrackedValue::live_instances, initial_instances);
}

}  // namespace