// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_storage.h
 *  \brief      MGL フォントストレージ
 *  \date       Since: August 2, 2026. 0:35:02 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_STORAGE_H_1785598502
#define INCGUARD_MGL_FONT_STORAGE_H_1785598502

#include <mgl/common/mgl_singleton.h>
#include <mgl/font/mgl_font_instance.h>
#include <mgl/hash/mgl_hash_fnv1a.h>
#include <mgl/stl/mgl_stl_memory.h>

namespace MGL::Font
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントキーを生成
 *  \param[in]  key     キーの文字列
 *  \param[in]  seed    シード値（省略時はkDefaultFontKeySeed）
 *  \return     キーから生成したハッシュ値
 */
/* ------------------------------------------------------------------------- */
constexpr FontKey MakeFontKey(const char *key, uint32_t seed = kDefaultFontKeySeed) noexcept
{
    return FontKey{Hash::FNV1a(key, seed)};
}

//! フォントストレージクラス
class FontStorage final : public SharedSingleton<FontStorage>
{
public:
    static STL::unique_ptr<FontStorage> &GetInstanceRef() noexcept;

    FontStorage() noexcept = default;

    bool Register(FontKey key, UniquePtr<IResource> &resource, UniquePtr<IRenderer> &renderer) noexcept;
    [[nodiscard]] SharedInstancePtr Get(FontKey key) noexcept;
    bool Unregister(FontKey key) noexcept;

private:
    STL::unordered_map<FontKey, SharedInstancePtr> _instances;
    std::mutex _mutex;
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_STORAGE_H_1785598502

// vim: et ts=4 sw=4 sts=4
