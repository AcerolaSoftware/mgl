// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_resource_ascii.h
 *  \brief      MGL ASCIIフォントリソース
 *  \date       Since: August 29, 2026. 23:21:48 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_RESOURCE_ASCII_H_1788013308
#define INCGUARD_MGL_FONT_RESOURCE_ASCII_H_1788013308

#include <mgl/font/mgl_font_i_resource.h>
#include <mgl/render/mgl_texture_storage.h>
#include <mgl/render/mgl_texture_with_bounds.h>

namespace MGL::Font
{
//! ASCIIフォントリソース
class AsciiFontResource : public IResource
{
public:
    AsciiFontResource(Render::TextureKey textureKey, uint32_t characterWidth, uint32_t characterHeight, const Vector2 &sourceOffset = Vector2()) noexcept;
    explicit AsciiFontResource(const Render::TextureWithBounds &textureBounds) noexcept;
    AsciiFontResource(
        const File::PathView &imagePath,
        uint32_t characterWidth,
        uint32_t characterHeight,
        const Vector2 &sourceOffset = Vector2(),
        Render::TextureLoaderKey loaderKey = Render::TextureStorage::kDefaultLoaderKey) noexcept;
    AsciiFontResource(
        const void *imageData,
        size_t dataSize,
        uint32_t characterWidth,
        uint32_t characterHeight,
        const Vector2 &sourceOffset = Vector2(),
        Render::TextureLoaderKey loaderKey = Render::TextureStorage::kDefaultLoaderKey) noexcept;

    [[nodiscard]] size_t GetIndex(char32_t character, ICF::FaceType faceType, uint32_t fontSize) const noexcept override;
    [[nodiscard]] const ICF::IResource::Properties &GetProperties() const noexcept override;
    [[nodiscard]] Origin GetOrigin() const noexcept override;
    [[nodiscard]] const Glyph *GetGlyph(size_t index, ICF::FaceType faceType, uint32_t fontSize) const noexcept override;
    [[nodiscard]] float GetLineAdvance(uint32_t fontSize) const noexcept override;

private:
    void Initialize() noexcept;

    Render::Texture _texture;
    Vector2 _characterSize;
    Vector2 _sourceOffset;
    Array<Glyph> _glyphs;
    ICF::IResource::Properties _properties;
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_RESOURCE_ASCII_H_1788013308

// vim: et ts=4 sw=4 sts=4
