// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_types.h
 *  \brief      MGL フォント関連定義
 *  \date       Since: August 2, 2026. 0:01:25 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_TYPES_H_1785596485
#define INCGUARD_MGL_FONT_TYPES_H_1785596485

#include <cstdint>

#include <mgl/hash/mgl_hash_fnv1a.h>

namespace MGL::Font
{
//! フォントリソースにアクセスするキーの型
enum class FontKey : uint32_t;

//! フォントキーを生成する際のハッシュのシード値
constexpr uint32_t kDefaultFontKeySeed = Hash::kFNV1aDefaultValue32;    // 32ビットの値なら何でもいい。衝突する場合は変更を。

//! フォントの原点位置
enum class Origin : uint8_t
{
    TopLeft,     //!< 左上
    BaseLine,    //!< ベースライン
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_TYPES_H_1785596485

// vim: et ts=4 sw=4 sts=4
