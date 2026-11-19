// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_resource_rasterized.h
 *  \brief      MGL ラスタライズフォントリソース
 *  \date       Since: September 24, 2026. 22:43:11 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_RESOURCE_RASTERIZED_H_1790257391
#define INCGUARD_MGL_FONT_RESOURCE_RASTERIZED_H_1790257391

#include <mgl/file/mgl_file_path_view.h>
#include <mgl/font/mgl_font_i_resource.h>
#include <mgl/render/mgl_texture_storage.h>
#include <mgl/render/mgl_texture_with_bounds.h>
#include <mgl/stl/mgl_stl_containers.h>

namespace MGL::Font
{
class RasterizedFontResource : public IResource
{
public:
    RasterizedFontResource(const MGL::File::PathView &path, const char *name) noexcept;

    [[nodiscard]] size_t GetIndex(char32_t character, ICF::FaceType faceType, uint32_t fontSize) const noexcept override;
    [[nodiscard]] const ICF::IResource::Properties &GetProperties() const noexcept override;
    [[nodiscard]] Origin GetOrigin() const noexcept override;
    [[nodiscard]] const Glyph *GetGlyph(size_t index, ICF::FaceType faceType, uint32_t fontSize) const noexcept override;
    [[nodiscard]] float GetLineAdvance(uint32_t fontSize) const noexcept override;

private:
    //! バイナリファイルのヘッダ
    struct BinaryHeader
    {
        alignas(4) uint32_t identify;        //!< 識別子
        alignas(4) uint32_t revision;        //!< リビジョン番号
        alignas(4) uint32_t faceCount;       //!< フォントフェイスの数
        alignas(4) uint32_t textureCount;    //!< テクスチャの数
        alignas(4) uint32_t maxHeight;       //!< 全ての文字の高さの最大値
        alignas(4) uint32_t flags;           //!< フラグ情報
    };
    static_assert(sizeof(BinaryHeader) == 24, "Invalid BinaryHeader size");

    //! バイナリファイルのチャンクヘッダ
    struct BinaryChunkHeader
    {
        alignas(4) uint32_t identify;     //!< 識別子
        alignas(4) uint32_t chunkSize;    //!< チャンクサイズ
    };
    static_assert(sizeof(BinaryChunkHeader) == 8, "Invalid BinaryChunkHeader size");

    //! フェイス情報
    struct FaceInfo
    {
        alignas(4) uint32_t faceType;         //!< フェイスタイプ
        alignas(4) uint32_t fontSize;         //!< フォントサイズ
        alignas(4) uint32_t glyphCount;       //!< グリフの数
        alignas(4) uint32_t alignmentSize;    //!< アライメントサイズ
        alignas(4) uint32_t maxHeight;        //!< 高さの最大値
    };
    static_assert(sizeof(FaceInfo) == 20, "Invalid FaceInfo size");

    //! グリフ情報
    struct GlyphInfo
    {
        alignas(4) char32_t code;             //!< 文字コード（UTF-32）
        alignas(4) uint32_t useCount;         //!< 使用回数
        alignas(2) uint16_t width;            //!< 幅
        alignas(2) uint16_t height;           //!< 高さ
        alignas(2) uint16_t advance;          //!< 送り幅
        alignas(2) int16_t bearingX;          //!< X方向のベアリング
        alignas(2) int16_t bearingY;          //!< Y方向のベアリング
        alignas(2) uint16_t textureX;         //!< テクスチャのX座標
        alignas(2) uint16_t textureY;         //!< テクスチャのY座標
        alignas(2) uint16_t textureWidth;     //!< テクスチャ上の幅
        alignas(2) uint16_t textureHeight;    //!< テクスチャ上の高さ
        alignas(2) uint16_t texturePage;      //!< テクスチャのページ
        alignas(4) uint32_t flags;            //!< フラグ情報
    };
    static_assert(sizeof(GlyphInfo) == 32, "Invalid GlyphInfo size");

    bool Load(const File::PathView &path, const char *name) noexcept;

    ICF::IResource::Properties _properties;
    bool _isValid{false};
    BinaryHeader _fontInfo{};
    STL::vector<Render::Texture> _textures;
    float _lineAdvance{0.0f};
    float _rubyOffset{0.0f};
    struct FontFace
    {
        FaceInfo info;
        Array<Glyph> glyphs;
    };
    STL::unordered_map<ICF::FaceType, FontFace> _faces;
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_RESOURCE_RASTERIZED_H_1790257391

// vim: et ts=4 sw=4 sts=4
