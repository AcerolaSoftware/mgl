/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_task_focus_stack.h
 *  \brief      MGL タスクのフォーカススタック
 *  \date       Since: April 13, 2026. 20:21:07 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_TASK_FOCUS_STACK_H_1776079267
#define INCGUARD_MGL_TASK_FOCUS_STACK_H_1776079267

#include <mgl/stl/mgl_stl_containers.h>
#include <mgl/task/mgl_task_instance_info.h>

namespace MGL::Task
{
//! フォーカスの状態
enum class FocusStatus : uint8_t
{
    None,    //!< フォーカスなし
    Fore,    //!< フォーカス中（スタックの先頭）
    Back     //!< バックグラウンドにて待機中（スタックの先頭以外）
};

//! タスクのフォーカススタック
class FocusStack
{
public:
    void Clear() noexcept;
    void Push(const InstanceInfo &instanceInfo) noexcept;
    void Remove(const InstanceInfo &instanceInfo) noexcept;
    bool Rewind(const InstanceInfo &instanceInfo) noexcept;

    [[nodiscard]] FocusStatus GetStatus(const InstanceInfo &instanceInfo) const noexcept;

private:
    STL::list<InstanceInfo> _list;
};
}    // namespace MGL::Task

#endif    // INCGUARD_MGL_TASK_FOCUS_STACK_H_1776079267

// vim: et ts=4 sw=4 sts=4
