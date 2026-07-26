/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_task_instance_info.h
 *  \brief      MGL タスクのインスタンス情報
 *  \date       Since: April 20, 2026. 21:06:23 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_TASK_INSTANCE_INFO_H_1776686783
#define INCGUARD_MGL_TASK_INSTANCE_INFO_H_1776686783

#include <mgl/task/mgl_task_defs.h>

namespace MGL::Task
{
//! タスクのインスタンス情報
struct InstanceInfo
{
    Identifier identifier{0};                            //!< タスクID
    SerialNumber serialNumber{SerialNumber::Invalid};    //!< シリアル番号
    uint32_t arrayIndex{0};                              //!< 配列上のインデックス

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      このインスタンス情報が有効であるかを取得
     *  \retval     true    有効
     *  \retval     false   無効
     *  \note       有効とは情報の内容が設定済みという状態であり、インスタンスの有効性ではない。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr bool IsValid() const noexcept
    {
        return serialNumber != SerialNumber::Invalid;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      等価比較オペレーター
     *  \param[in]  rhs     右辺値
     *  \retval     true    右辺値と等価
     *  \retval     false   右辺値と不等価
     */
    /* ------------------------------------------------------------------------- */
    constexpr bool operator==(const InstanceInfo &rhs) const noexcept
    {
        return identifier == rhs.identifier &&
               serialNumber == rhs.serialNumber &&
               arrayIndex == rhs.arrayIndex;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      不等価比較オペレーター
     *  \param[in]  rhs     右辺値
     *  \retval     true    右辺値と不等価
     *  \retval     false   右辺値と等価
     */
    /* ------------------------------------------------------------------------- */
    constexpr bool operator!=(const InstanceInfo &rhs) const noexcept
    {
        return identifier != rhs.identifier ||
               serialNumber != rhs.serialNumber ||
               arrayIndex != rhs.arrayIndex;
    }
};
}    // namespace MGL::Task

#endif    // INCGUARD_MGL_TASK_INSTANCE_INFO_H_1776686783

// vim: et ts=4 sw=4 sts=4
