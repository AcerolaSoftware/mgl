// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_resource_rasterized.cc
 *  \brief      MGL ラスタライズフォントリソース
 *  \date       Since: September 24, 2026. 22:43:35 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/font/mgl_font_resource_rasterized.h>

#include <mgl/file/mgl_file_exception.h>
#include <mgl/file/mgl_file_throwing_handle.h>

namespace MGL::Font
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      コンストラクタ
 *  \param[in]  path    フォントファイル一式があるディレクトリのパス
 *  \param[in]  name    フォント名
 */
/* ------------------------------------------------------------------------- */
RasterizedFontResource::RasterizedFontResource(const File::PathView &path, const char *name) noexcept
    : _isValid(Load(path, name))
{
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントの読み込み
 *  \param[in]  path    フォントファイル一式があるディレクトリのパス
 *  \param[in]  name    フォント名
 *  \retval     true    成功
 *  \retval     false   失敗
 */
/* ------------------------------------------------------------------------- */
bool RasterizedFontResource::Load(const File::PathView &path, const char *name) noexcept
{
    // メトリクス情報を読み込み
    try
    {
        const auto metricsFilePath = path.Append((STL::string(name) + "_metrics.bin").c_str());
        File::ThrowingHandle handle(metricsFilePath);

        // フォント情報を読み込み
        handle.Read(&_fontInfo, sizeof(BinaryHeader));

        // ヘッダの識別子をチェック
        if (_fontInfo.identify != Hash::FNV1a("FontMetricsV2"))
        {
            MGL_ERROR("[RasterizedFont] %s is not metrics file.", metricsFilePath.GetCString());
            return false;
        }

        // リビジョンチェック
        if (_fontInfo.revision != 0)
        {
            MGL_ERROR("[RasterizedFont] Metrics revision %s is not supported.", _fontInfo.revision);
            return false;
        }

        // テクスチャの読み込み
        for (uint32_t i = 0; i < _fontInfo.textureCount; i++)
        {
            Render::Texture texture;

            // Note: このパスの生成はもうちょっと工夫したいところ
            constexpr int kPathSize = 512;
            char texturePath[kPathSize];
            if (snprintf(texturePath, kPathSize, "%s_%02d.png", path.Append(name).GetCString(), i) >= kPathSize)
            {
                texturePath[kPathSize - 1] = '\0';
            }

            texture.Load(texturePath);
            if (!texture)
            {
                MGL_ERROR("[RasterizedFont] Failed to load texture: %s", texturePath);
                return false;
            }

            _textures.push_back(texture);
        }

        // 各チャンクを読み込み
        while (!handle.IsEOF())
        {
            BinaryChunkHeader chunkHeader = {};
            handle.Read(&chunkHeader, sizeof(BinaryChunkHeader));

            // フェイスチャンク
            if (chunkHeader.identify == Hash::FNV1a("FaceChunk"))
            {
                // フェイス情報を読み取り
                FaceInfo faceInfo = {};
                handle.Read(&faceInfo, sizeof(FaceInfo));

                // マップにフェイスを新規作成
                auto &face = _faces[static_cast<ICF::FaceType>(faceInfo.faceType)];
                face.info = faceInfo;
                face.glyphs.New(face.info.glyphCount);

                // グリフ情報を読み込み
                auto binaryGlyphs = STL::make_unique<GlyphInfo[]>(face.info.glyphCount);
                handle.Read(binaryGlyphs.get(), sizeof(GlyphInfo) * face.info.glyphCount);

                // 読み込んだグリフ情報からテーブルを構築
                for (size_t i = 0; i < face.info.glyphCount; i++)
                {
                    const auto &binGlyph = binaryGlyphs[i];
                    auto *glyph = face.glyphs.GetPtr(i);
                    if (glyph == nullptr)
                    {
                        continue;
                    }

                    glyph->code = binGlyph.code;
                    glyph->size = Vector2(static_cast<float>(binGlyph.width), static_cast<float>(binGlyph.height));
                    glyph->advance = static_cast<float>(binGlyph.advance);
                    glyph->bearing = Vector2(static_cast<float>(binGlyph.bearingX), static_cast<float>(binGlyph.bearingY));

                    if (binGlyph.texturePage < _fontInfo.textureCount)
                    {
                        glyph->texture = Render::TextureWithBounds(
                            _textures[binGlyph.texturePage],
                            Rectangle(
                                static_cast<float>(binGlyph.textureX),
                                static_cast<float>(binGlyph.textureY),
                                static_cast<float>(binGlyph.textureWidth),
                                static_cast<float>(binGlyph.textureHeight)));
                    }
                    else
                    {
                        glyph->texture = {};
                    }
                }
            }
            // 未対応のチャンクはスキップ
            else
            {
                handle.Skip(chunkHeader.chunkSize);
            }
        }
    }
    catch (const File::Exception &fileException)
    {
        MGL_ERROR(fileException.what());
        return false;
    }

    // 行の送りサイズをグリフの高さの最大値に設定
    _lineAdvance = static_cast<float>(_fontInfo.maxHeight);

    // ルビがあるなら追加で色々設定
    if (const auto &m = _faces.find(ICF::FaceType::Ruby); m != _faces.end())
    {
        _rubyOffset = _lineAdvance;
        _lineAdvance += static_cast<float>(m->second.info.maxHeight);
        _properties.validFaces.Set(ICF::FaceType::Ruby);
    }

    return true;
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
size_t RasterizedFontResource::GetIndex(
    char32_t character,
    ICF::FaceType faceType,
    [[maybe_unused]] uint32_t fontSize) const noexcept
{
    const auto &m = _faces.find(faceType);
    if (m == _faces.end())
    {
        return SIZE_MAX;
    }
    const auto &face = m->second;

    size_t min = 0;
    size_t max = face.info.glyphCount;

    do
    {
        const size_t index = min + ((max - min) / 2);
        const auto value = face.glyphs[index].code;

        if (value == character)
        {
            return index;
        }
        else if (value > character)
        {
            max = index;
        }
        else if (value < character)
        {
            min = index + 1;
        }

    } while (min != max);

    return SIZE_MAX;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      変換元リソースのプロパティを取得
 *  \return     変換元リソースのプロパティ
 */
/* ------------------------------------------------------------------------- */
const ICF::IResource::Properties &RasterizedFontResource::GetProperties() const noexcept
{
    return _properties;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントの原点位置を取得
 *  \return     フォントの原点位置
 */
/* ------------------------------------------------------------------------- */
Origin RasterizedFontResource::GetOrigin() const noexcept
{
    return Origin::BaseLine;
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
const Glyph *RasterizedFontResource::GetGlyph(
    size_t index,
    ICF::FaceType faceType,
    [[maybe_unused]] uint32_t fontSize) const noexcept
{
    const auto &m = _faces.find(faceType);
    if (m == _faces.end())
    {
        return nullptr;
    }
    const auto &face = m->second;

    if (index >= face.info.glyphCount)
    {
        return nullptr;
    }

    return &face.glyphs[index];
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      改行の送りサイズを取得
 *  \param[in]  fontSize    フォントサイズ
 *  \return     改行の送りサイズ
 */
/* ------------------------------------------------------------------------- */
float RasterizedFontResource::GetLineAdvance([[maybe_unused]] uint32_t fontSize) const noexcept
{
    return _lineAdvance;
}
}    // namespace MGL::Font

// vim: et ts=4 sw=4 sts=4
