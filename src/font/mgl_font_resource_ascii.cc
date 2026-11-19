// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_resource_ascii.cc
 *  \brief      MGL ASCIIフォントリソース
 *  \date       Since: August 29, 2026. 23:23:57 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/font/mgl_font_resource_ascii.h>

namespace MGL::Font
{
namespace
{
constexpr size_t kGlyphSize = 0x80;    // グリフの数
}
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      コンストラクタ（テクスチャキーで初期化）
 *  \param[in]  textureKey      テクスチャキー
 *  \param[in]  characterWidth  文字の幅
 *  \param[in]  characterHeight 文字の高さ
 *  \param[in]  sourceOffset    テクスチャの参照元座標のオフセット
 */
/* ------------------------------------------------------------------------- */
AsciiFontResource::AsciiFontResource(
    Render::TextureKey textureKey,
    uint32_t characterWidth,
    uint32_t characterHeight,
    const Vector2 &sourceOffset) noexcept
    : _texture(textureKey)
    , _characterSize(static_cast<float>(characterWidth), static_cast<float>(characterHeight))
    , _sourceOffset(sourceOffset)
{
    Initialize();
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      コンストラクタ（領域付きテクスチャで初期化）
 *  \param[in]  textureBounds   領域付きテクスチャ
 */
/* ------------------------------------------------------------------------- */
AsciiFontResource::AsciiFontResource(const Render::TextureWithBounds &textureBounds) noexcept
    : _texture(textureBounds.GetTexture())
    , _characterSize(textureBounds.GetBounds().width / 16.0f, textureBounds.GetBounds().height / 8.0f)
    , _sourceOffset(textureBounds.GetBounds().GetPosition())
{
    Initialize();
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      コンストラクタ（ファイルから画像を読み込み）
 *  \param[in]  imagePath       画像ファイルのパス
 *  \param[in]  characterWidth  文字の幅
 *  \param[in]  characterHeight 文字の高さ
 *  \param[in]  sourceOffset    テクスチャの参照元座標のオフセット
 *  \param[in]  loaderKey       テクスチャローダーのキー
 */
/* ------------------------------------------------------------------------- */
AsciiFontResource::AsciiFontResource(
    const File::PathView &imagePath,
    uint32_t characterWidth,
    uint32_t characterHeight,
    const Vector2 &sourceOffset,
    Render::TextureLoaderKey loaderKey) noexcept
    : _texture(imagePath, false, loaderKey)
    , _characterSize(static_cast<float>(characterWidth), static_cast<float>(characterHeight))
    , _sourceOffset(sourceOffset)
{
    Initialize();
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      コンストラクタ（メモリ上の画像データから読み込み）
 *  \param[in]  imageData       画像データのアドレス
 *  \param[in]  dataSize        画像データのサイズ
 *  \param[in]  characterWidth  文字の幅
 *  \param[in]  characterHeight 文字の高さ
 *  \param[in]  sourceOffset    テクスチャの参照元座標のオフセット
 *  \param[in]  loaderKey       テクスチャローダーのキー
 */
/* ------------------------------------------------------------------------- */
AsciiFontResource::AsciiFontResource(
    const void *imageData,
    size_t dataSize,
    uint32_t characterWidth,
    uint32_t characterHeight,
    const Vector2 &sourceOffset,
    Render::TextureLoaderKey loaderKey) noexcept
    : _texture(imageData, dataSize, false, loaderKey)
    , _characterSize(static_cast<float>(characterWidth), static_cast<float>(characterHeight))
    , _sourceOffset(sourceOffset)
{
    Initialize();
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      Unicodeの符号位置に対応したインデックスを取得
 *  \param[in]  character   取得するUTF-32符号
 *  \param[in]  faceType    書体
 *  \param[in]  fontSize    フォントサイズ
 *  \return     対応したグリフのインデックス。見つからない場合は SIZE_MAX。
 */
/* ------------------------------------------------------------------------- */
size_t AsciiFontResource::GetIndex(
    char32_t character,
    [[maybe_unused]] ICF::FaceType faceType,
    [[maybe_unused]] uint32_t fontSize) const noexcept
{
    auto index = static_cast<size_t>(character);

    if (index >= kGlyphSize)
    {
        index = '?';
    }

    return index;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      変換元リソースのプロパティを取得
 *  \return     変換元リソースのプロパティ
 */
/* ------------------------------------------------------------------------- */
const ICF::IResource::Properties &AsciiFontResource::GetProperties() const noexcept
{
    return _properties;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントの原点位置を取得
 *  \return     フォントの原点位置
 */
/* ------------------------------------------------------------------------- */
Origin AsciiFontResource::GetOrigin() const noexcept
{
    return Origin::TopLeft;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      グリフを取得
 *  \param[in]  index       取得するグリフのインデックス
 *  \param[in]  faceType    フェイスタイプ
 *  \param[in]  fontSize    フォントサイズ
 *  \return     対応するグリフ情報。見つからない場合はnullptr。
 */
/* ------------------------------------------------------------------------- */
const Glyph *AsciiFontResource::GetGlyph(
    size_t index,
    [[maybe_unused]] ICF::FaceType faceType,
    [[maybe_unused]] uint32_t fontSize) const noexcept
{
    if (index >= kGlyphSize)
    {
        return nullptr;
    }

    return &_glyphs[index];
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      改行の送りサイズを取得
 *  \param[in]  fontSize    フォントサイズ
 *  \return     改行の送りサイズ
 */
/* ------------------------------------------------------------------------- */
float AsciiFontResource::GetLineAdvance([[maybe_unused]] uint32_t fontSize) const noexcept
{
    return _characterSize.y;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      初期化処理
 */
/* ------------------------------------------------------------------------- */
void AsciiFontResource::Initialize() noexcept
{
    // グリフテーブルを構築
    _glyphs.New(kGlyphSize);
    _glyphs.ForEach([&](const auto index, auto &glyph)
    {
        glyph.code = static_cast<char32_t>(index);
        glyph.size = _characterSize;
        glyph.advance = _characterSize.x;
        glyph.bearing = Vector2(0.0f, 0.0f);

        if (glyph.code == ' ')
        {
            glyph.texture = Render::TextureWithBounds();
        }
        else
        {
            const Vector2 texturePosition(
                static_cast<float>(index & 0xFu) * glyph.size.x,
                static_cast<float>((index >> 4u) & 0xFu) * glyph.size.y);

            glyph.texture = Render::TextureWithBounds(
                _texture,
                Rectangle(texturePosition, _characterSize));
        };
    });

    // グリフのプロパティを初期化
    _properties.canVariableSize = false;
    _properties.isCompatibleUnicode = true;
    _properties.validFaces.Set(ICF::FaceType::Normal);
}
}    // namespace MGL::Font

// vim: et ts=4 sw=4 sts=4
