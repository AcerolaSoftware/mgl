// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_i_resource.h
 *  \brief      MGL グリフ格納インターフェース
 *  \date       Since: August 1, 2026. 23:59:31 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_I_RESOURCE_H_1785596371
#define INCGUARD_MGL_FONT_I_RESOURCE_H_1785596371

#include <mgl/common/containers/mgl_array.h>
#include <mgl/font/mgl_font_glyph.h>
#include <mgl/font/mgl_font_types.h>
#include <mgl/icf/mgl_icf_i_resource.h>

namespace MGL::Font
{
//! グリフ格納インターフェース
class IResource : public ICF::IResource
{
public:
    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      デストラクタ
     */
    /* ------------------------------------------------------------------------- */
    ~IResource() noexcept override = default;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      Unicodeの符号位置に対応したインデックスを取得
     *  \param[in]  character   取得するUTF-32符号
     *  \param[in]  faceType    書体
     *  \param[in]  fontSize    フォントサイズ
     *  \return     対応したグリフのインデックス。見つからない場合は SIZE_MAX。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] size_t GetIndex(char32_t character, ICF::FaceType faceType, uint32_t fontSize) const noexcept override = 0;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      変換元リソースのプロパティを取得
     *  \return     変換元リソースのプロパティ
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] const ICF::IResource::Properties &GetProperties() const noexcept override = 0;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      フォントの原点位置を取得
     *  \return     フォントの原点位置
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] virtual Origin GetOrigin() const noexcept = 0;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      グリフを取得
     *  \param[in]  index       取得するグリフのインデックス
     *  \param[in]  faceType    フェイスタイプ
     *  \param[in]  fontSize    フォントサイズ
     *  \return     対応するグリフ情報。見つからない場合はnullptr。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] virtual const Glyph *GetGlyph(size_t index, ICF::FaceType faceType, uint32_t fontSize) const noexcept = 0;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      改行の送りサイズを取得
     *  \param[in]  fontSize    フォントサイズ
     *  \return     改行の送りサイズ
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] virtual float GetLineAdvance(uint32_t fontSize) const noexcept = 0;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      ルビのオフセット値を取得
     *  \param[in]  fontSize    フォントサイズ
     *  \return     ルビのオフセット値
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] virtual float GetRubyOffset(uint32_t fontSize) const noexcept
    {
        (void)fontSize;
        return 0.0f;
    }
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_I_RESOURCE_H_1785596371

// vim: et ts=4 sw=4 sts=4
