
#include "ExecutorImpl.hpp"

#include <algorithm>

#include "CmderFactory.hpp"
#include "Singleton.hpp"

namespace adas
{

ExecutorImpl::ExecutorImpl(const Pose& pose) noexcept : poseHandler(pose)
{
}

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    // 获取命令对应的任务编排列表
    const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands);

    // 逐个执行命令，并执行命令返回的原子操作组
    std::for_each(cmders.begin(), cmders.end(), [this](const Cmder& cmder) noexcept {
        const auto actionGroup = cmder(poseHandler);
        actionGroup.DoOperate(poseHandler);
    });
}

Pose ExecutorImpl::Query() const noexcept
{
    return poseHandler.Query();
}

Executor* Executor::NewExecutor(const Pose& pose) noexcept
{
    return new ExecutorImpl(pose);
}

}  // namespace adas
