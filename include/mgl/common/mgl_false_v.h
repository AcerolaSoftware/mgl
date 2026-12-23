/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_false_v.h
 *  \brief      MGL テンプレート内で評価後にfalseを表すための定義
 *  \date       Since: December 20, 2026. 15:27:43 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FALSE_V_H_1797748063
#define INCGUARD_MGL_FALSE_V_H_1797748063

namespace MGL
{
//! テンプレート内で評価後にfalseを表すための定義
template <class T>
constexpr bool kFalse = false;
}    // namespace MGL

#endif    // INCGUARD_MGL_FALSE_V_H_1797748063

// vim: et ts=4 sw=4 sts=4
