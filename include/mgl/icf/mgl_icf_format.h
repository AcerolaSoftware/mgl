// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_format.h
 *  \brief      MGL ICF文字列整形
 *  \date       Since: August 16, 2026. 19:19:51 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_ICF_FORMAT_H_1786875591
#define INCGUARD_MGL_ICF_FORMAT_H_1786875591

#include <mgl/icf/mgl_icf_i_resource.h>
#include <mgl/icf/mgl_icf_string.h>
#include <mgl/text/mgl_text_format_argument.h>

namespace MGL::ICF
{
String Format(const StringView &string, const IResource &resource, const Text::FormatArgs &args) noexcept;

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      ICF文字列の整形
 *  \param[in]  string      整形する文字列
 *  \param[in]  resource    変換元のリソース
 *  \param[in]  args        引数
 *  \return     整形後のICF文字列
 */
/* ------------------------------------------------------------------------- */
template <class... Args>
String Format(const StringView &string, const IResource &resource, const Args &...args) noexcept
{
    return Format(string, resource, {args...});
}
}    // namespace MGL::ICF

#endif    // INCGUARD_MGL_ICF_FORMAT_H_1786875591

// vim: et ts=4 sw=4 sts=4
