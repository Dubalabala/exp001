
#include <gtest/gtest.h>

#include <memory>

#include "Executor.hpp"
#include "PoseEq.hpp"

namespace adas
{

// 测试1：普通状态下执行 TR
// 左转90度 -> 前进1格 -> 左转90度
TEST(ExecutorTurnRoundTest, should_normal_tr_build_left_forward_left)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when
    executor->Execute("TR");

    // then
    const Pose target{0, 1, 'W'};
    ASSERT_EQ(target, executor->Query());
}

// 测试2：加速状态下执行 FTR
// 前进1格 -> 左转90度 -> 前进1格 -> 左转90度
TEST(ExecutorTurnRoundTest, should_fast_tr_build_forward_left_forward_left)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when
    executor->Execute("FTR");

    // then
    const Pose target{1, 1, 'W'};
    ASSERT_EQ(target, executor->Query());
}

// 测试3：倒车状态下执行 BTR
// TR 不受倒车状态影响，因此忽略掉头指令
TEST(ExecutorTurnRoundTest, in_the_B_state_the_reverse_command_will_be_ignored)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when
    executor->Execute("BTR");

    // then
    const Pose target{0, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}

}  // namespace adas
