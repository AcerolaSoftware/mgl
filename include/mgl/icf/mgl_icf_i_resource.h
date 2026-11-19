/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_i_resource.h
 *  \brief      MGL ICF変換元リソースのインターフェース
 *  \date       Since: August 20, 2026. 19:57:23 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_ICF_I_RESOURCE_H_1787223443
#define INCGUARD_MGL_ICF_I_RESOURCE_H_1787223443

#include <mgl/icf/mgl_icf_types.h>

namespace MGL::ICF
{

//! 変換元リソースのインターフェース
class IResource
{
public:
    //! 変換元リソースのプロパティ
    struct Properties
    {
        EnumBitFlags<FaceType> validFaces;    //!< 有効な書体
        bool canVariableSize{false};          //!< 可変サイズに対応しているか
        bool isCompatibleUnicode{false};      //!< インデックスがUnicodeの符号位置と同じであるか
    };

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      デストラクタ
     */
    /* ------------------------------------------------------------------------- */
    virtual ~IResource() noexcept = default;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      Unicodeの符号位置に対応したインデックスを取得
     *  \param[in]  character   取得するUTF-32符号
     *  \param[in]  faceType    書体
     *  \param[in]  fontSize    フォントサイズ
     *  \return     対応したグリフのインデックス。見つからない場合は SIZE_MAX。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] virtual size_t GetIndex(char32_t character, FaceType faceType, uint32_t fontSize) const noexcept = 0;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      変換元リソースのプロパティを取得
     *  \return     変換元リソースのプロパティ
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] virtual const Properties &GetProperties() const noexcept = 0;
};
}    // namespace MGL::ICF

#endif    // INCGUARD_MGL_ICF_I_RESOURCE_H_1787223443

// vim: et ts=4 sw=4 sts=4
