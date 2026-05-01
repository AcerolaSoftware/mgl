// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_task_weak_node.cc
 *  \brief      MGL 弱参照タスクノード
 *  \date       Since: June 3, 2021. 10:48:10 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/task/mgl_task_weak_node.h>

#include <mgl/task/mgl_task_node_list.h>

namespace MGL::Task
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      ノードの取得
 *  \return     参照先のタスクノード．既に寿命が切れている場合はnullptr
 */
/* ------------------------------------------------------------------------- */
Node *WeakNode::Get() const noexcept
{
    // 保持しているインスタンス情報が無効であれば失敗
    if (!_instanceInfo.IsValid())
    {
        return nullptr;
    }

    // インデックスからノードの要素を取得
    const auto *nodeElement = NodeList::GetInstance().GetElement(_instanceInfo.arrayIndex);
    if (nodeElement == nullptr)
    {
        return nullptr;
    }

    // ノードが保持するインスタンス情報を取得
    const auto &instanceInfo = nodeElement->node->GetInstanceInfo();
    if (!instanceInfo.IsValid())
    {
        return nullptr;
    }

    // ノードのインスタンス情報と一致していなければ失敗
    if (_instanceInfo != instanceInfo)
    {
        return nullptr;
    }

    return nodeElement->node.get();
}
};    // namespace MGL::Task

// vim: et ts=4 sw=4 sts=4
