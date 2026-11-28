
#include "ActionGroup.hpp"

#include <algorithm>
#include <functional>
#include <vector>

namespace adas
{

// 前进一步
class ForwarAction final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.Move();
    }
};

// 后退一步
class BackwarAction final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.Move();
    }
};

// 左转
class TurnLeftAction final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.TurnLeft();
    }
};

// 倒车状态下的左转操作
class ReverseTurnLeftAction final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.TurnLeft();
    }
};

// 右转
class TurnRightAction final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.TurnRight();
    }
};

// 倒车状态下的右转操作
class ReverseTurnRightAction final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.TurnRight();
    }
};

// 切换加速状态
class BeFaseAction final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.Fast();
    }
};

// 切换倒车状态
class BeReverseAction final
{
public:
    void operator()(PoseHandler& poseHandler) const noexcept
    {
        poseHandler.Reverse();
    }
};

ActionGroup::ActionGroup(const std::list<ActionType>& actions) noexcept : actions(actions)
{
}

void ActionGroup::PushAction(const ActionType actionType) noexcept
{
    actions.push_back(actionType);
}

void ActionGroup::DoOperate(PoseHandler& poseHandler) const noexcept
{
    static std::vector<std::function<void(PoseHandler&)>> actionVec = {
        ForwarAction(),    BackwarAction(),          TurnLeftAction(), ReverseTurnLeftAction(),
        TurnRightAction(), ReverseTurnRightAction(), BeFaseAction(),   BeReverseAction()};

    std::for_each(actions.begin(), actions.end(), [&poseHandler](const ActionType actionType) noexcept {
        actionVec[static_cast<uint16_t>(actionType)](poseHandler);
    });
}

}  // namespace adas
