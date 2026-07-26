/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_task_focus_stack.cc
 *  \brief      MGL タスクのフォーカスリスト
 *  \date       Since: April 13, 2026. 20:24:46 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/task/mgl_task_focus_stack.h>

#include <algorithm>

namespace MGL::Task
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォーカススタックのクリア
 */
/* ------------------------------------------------------------------------- */
void FocusStack::Clear() noexcept
{
    _list.clear();
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォーカスするタスクをプッシュ
 *  \param[in]  instanceInfo  フォーカスするタスクのインスタンス情報
 */
/* ------------------------------------------------------------------------- */
void FocusStack::Push(const InstanceInfo &instanceInfo) noexcept
{
    _list.push_front(instanceInfo);
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      特定のタスクをフォーカススタックから削除
 *  \param[in]  instanceInfo  削除するタスクのインスタンス情報
 */
/* ------------------------------------------------------------------------- */
void FocusStack::Remove(const InstanceInfo &instanceInfo) noexcept
{
    if (_list.empty())
    {
        return;
    }

    _list.remove_if([instanceInfo](const InstanceInfo &target)
    {
        return instanceInfo == target;
    });
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォーカスを指定タスクになるまで戻す
 *  \param[in]  instanceInfo    対象タスク
 *  \retval     true            成功（対象タスクがフォーカスになるまで戻した）
 *  \retval     false           失敗（対象タスクがフォーカススタックに存在しない）
 */
/* ------------------------------------------------------------------------- */
bool FocusStack::Rewind(const InstanceInfo &instanceInfo) noexcept
{
    if (_list.empty())
    {
        return false;
    }
    
    const auto it = std::find(_list.begin(), _list.end(), instanceInfo);
    if (it == _list.end())
    {
        return false;
    }

    while (_list.begin() != it)
    {
        _list.pop_front();
    }

    return true;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      指定タスクのフォーカス状態を取得
 *  \param[in]  instanceInfo    チェックするタスクのインスタンス情報
 *  \return     フォーカス状態
 */
/* ------------------------------------------------------------------------- */
FocusStatus FocusStack::GetStatus(const InstanceInfo &instanceInfo) const noexcept
{
    if (_list.empty())
    {
        return FocusStatus::None;
    }
    
    const auto it = std::find(_list.begin(), _list.end(), instanceInfo);

    // 先頭に存在していれば Fore
    if (it == _list.begin())
    {
        return FocusStatus::Fore;
    }

    // 見つからなければ None
    if (it == _list.end())
    {
        return FocusStatus::None;
    }

    // それ以外は Back
    return FocusStatus::Back;
}
}    // namespace MGL::Task

// vim: et ts=4 sw=4 sts=4
