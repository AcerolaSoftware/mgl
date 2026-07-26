/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_task_node.cc
 *  \brief      MGL タスクノード
 *  \date       Since: April 23, 2026. 21:51:40 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/task/mgl_task_node.h>

#include <mgl/task/mgl_task_node_list.h>

namespace MGL::Task
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      初期化処理
 *  \param[in]  serialNumber    このタスクのシリアル番号
 *  \param[in]  arrayIndex      このタスクの配列上のインデックス
 */
/* ------------------------------------------------------------------------- */
void Node::Initialize(SerialNumber serialNumber, uint32_t arrayIndex) noexcept
{
    // シリアル番号が設定済みであれば多重初期化になるため実行しない。
    if (_instanceInfo.serialNumber != SerialNumber::Invalid)
    {
        return;
    }

    _instanceInfo.serialNumber = serialNumber;
    _instanceInfo.arrayIndex = arrayIndex;

    OnInitialize();
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      タスクの実行
 *  \param[in]  stage   実行ステージ
 */
/* ------------------------------------------------------------------------- */
void Node::Execute(ExecuteStage stage) noexcept
{
    OnExecute(stage);
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      このタスクをフォーカスに設定
 */
/* ------------------------------------------------------------------------- */
void Node::Focus() const noexcept
{
    // インスタンス情報が未設定（初期化前）の状態では実行しない。
    if (!_instanceInfo.IsValid())
    {
        return;
    }

    auto &focusStack = NodeList::GetInstance().GetFocusStack();

    focusStack.Remove(_instanceInfo);
    focusStack.Push(_instanceInfo);
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      このタスクのフォーカスを解除
 */
/* ------------------------------------------------------------------------- */
void Node::Unfocus() const noexcept
{
    // インスタンス情報が未設定（初期化前）の状態では実行しない。
    if (!_instanceInfo.IsValid())
    {
        return;
    }

    auto &focusStack = NodeList::GetInstance().GetFocusStack();

    focusStack.Remove(_instanceInfo);
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      このタスクまでフォーカスを戻す
 *  \retval     true    成功
 *  \retval     false   失敗
 */
/* ------------------------------------------------------------------------- */
bool Node::RewindFocus() const noexcept
{
    // インスタンス情報が未設定（初期化前）の状態では実行しない。
    if (!_instanceInfo.IsValid())
    {
        return false;
    }

    auto &focusStack = NodeList::GetInstance().GetFocusStack();

    return focusStack.Rewind(_instanceInfo);
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      このタスクのフォーカス状態を取得
 *  \return     フォーカス状態
 */
/* ------------------------------------------------------------------------- */
FocusStatus Node::GetFocusStatus() const noexcept
{
    // インスタンス情報が未設定の場合は常にNone。
    if (!_instanceInfo.IsValid())
    {
        return FocusStatus::None;
    }

    const auto &focusStack = NodeList::GetInstance().GetFocusStack();

    return focusStack.GetStatus(_instanceInfo);
}
}    // namespace MGL::Task

// vim: et ts=4 sw=4 sts=4
