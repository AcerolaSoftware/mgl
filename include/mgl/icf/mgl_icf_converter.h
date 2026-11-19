// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_converter.h
 *  \brief      MGL ICF変換
 *  \date       Since: August 15, 2026. 23:16:22 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_ICF_CONVERTER_H_1786803382
#define INCGUARD_MGL_ICF_CONVERTER_H_1786803382

#include <mgl/icf/mgl_icf_i_resource.h>
#include <mgl/icf/mgl_icf_string.h>
#include <mgl/stl/mgl_stl_string.h>

namespace MGL::ICF
{
String UnicodeToICF(
    const STL::string &text,
    const IResource &resource,
    bool enableFormat,
    bool enableTag) noexcept;
}    // namespace MGL::ICF

#endif    // INCGUARD_MGL_ICF_CONVERTER_H_1786803382

// vim: et ts=4 sw=4 sts=4
