// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_string.cc
 *  \brief      MGL ICF文字列
 *  \date       Since: August 15, 2026. 1:10:22 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/icf/mgl_icf_string.h>

namespace MGL::ICF
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      符号の追加
 *  \param[in]  code    追加する符号
 */
/* ------------------------------------------------------------------------- */
bool String::Append(Code code) noexcept
{
    if (code == Code::Ignore ||
        code == Code::InvalidControl ||
        code == Code::InvalidIndex)
    {
        return false;
    }

    _array.push_back(code);
    RefreshStringView();

    return true;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      制御符号の追加
 *  \param[in]  controlCode     追加する制御符号
 *  \retval     true            成功
 *  \retval     false           失敗
 */
/* ------------------------------------------------------------------------- */
bool String::Append(const ControlCode &controlCode) noexcept
{
    if (!controlCode.IsValid())
    {
        return false;
    }

    _array.push_back(controlCode.GetCode());

    RefreshStringView();

    return true;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      インデックス符号の追加
 *  \param[in]  indexCode   追加するインデックス符号
 *  \retval     true        成功
 *  \retval     false       失敗
 */
/* ------------------------------------------------------------------------- */
bool String::Append(const IndexCode &indexCode) noexcept
{
    if (!indexCode.IsValid())
    {
        return false;
    }

    if (indexCode.HasExtendCode())
    {
        _array.push_back(indexCode.GetExtendCode());
    }

    _array.push_back(indexCode.GetIndexCode());

    RefreshStringView();

    return true;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      ICF文字列を追加
 */
/* ------------------------------------------------------------------------- */
void String::Append(const String &string) noexcept
{
    for (const auto &code : string)
    {
        _array.push_back(code);
    }

    RefreshStringView();
}
}    // namespace MGL::ICF

// vim: et ts=4 sw=4 sts=4
