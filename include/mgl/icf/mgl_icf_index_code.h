// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_index_code.h
 *  \brief      MGL ICFインデックス符号
 *  \date       Since: August 11, 2026. 15:57:39 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_ICF_INDEX_CODE_H_1786431459
#define INCGUARD_MGL_ICF_INDEX_CODE_H_1786431459

#include <mgl/icf/mgl_icf_types.h>

namespace MGL::ICF
{
//! インデックス符号
class IndexCode
{
public:
    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     */
    /* ------------------------------------------------------------------------- */
    constexpr IndexCode() noexcept = default;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ（インデックス指定）
     *  \param[in]  index   インデックス
     */
    /* ------------------------------------------------------------------------- */
    explicit constexpr IndexCode(size_t index) noexcept
    {
        Set(index);
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ（ICFインデックス符号のみ指定））
     *  \param[in]  indexCode   インデックス符号
     */
    /* ------------------------------------------------------------------------- */
    explicit constexpr IndexCode(Code indexCode) noexcept
        : _indexCode(indexCode)
        , _extCode(Code::Ignore)
    {
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ（ICFインデックス符号と拡張符号のペアで指定）
     *  \param[in]  extendCode  拡張符号
     *  \param[in]  indexCode   インデックス符号
     */
    /* ------------------------------------------------------------------------- */
    constexpr IndexCode(Code extendCode, Code indexCode) noexcept
        : _indexCode(indexCode)
        , _extCode(extendCode)
    {
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      インデックスの設定
     *  \param[in]  index   インデックス
     *  \retval     true    成功
     *  \retval     false   失敗
     */
    /* ------------------------------------------------------------------------- */
    constexpr bool Set(size_t index) noexcept
    {
        // 符号化できるのは最大29ビットなため、それ以上の値を受けた場合は失敗とする。
        if (index >= 0x1FFFFFFF)
        {
            return false;
        }

        // インデックス符号と拡張符号の生成
        _indexCode = static_cast<Code>(index & 0x7FFFu);
        _extCode = (index >= 0x7FFF)
                       ? static_cast<Code>((index >> 15u) | 0x8000u)
                       : Code::Ignore;

        return true;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      インデックスの取得
     *  \return     インデックス。無効な場合はsize_t型の最大値。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr size_t GetIndex() const noexcept
    {
        if (!IsValid())
        {
            return SIZE_MAX;
        }

        auto index = static_cast<size_t>(_indexCode);

        if (HasExtendCode())
        {
            index |= (static_cast<size_t>(_extCode) & 0x3FFFu) << 15u;
        }

        return index;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      有効性の取得
     *  \retval     true    有効
     *  \retval     false   無効
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr bool IsValid() const noexcept
    {
        return _indexCode != Code::InvalidIndex;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      拡張符号を持っているかを取得
     *  \retval     true    持っている
     *  \retval     false   持っていない
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr bool HasExtendCode() const noexcept
    {
        return _extCode != Code::Ignore;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      インデックス符号を取得
     *  \return     インデックス符号
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr Code GetIndexCode() const noexcept
    {
        return _indexCode;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      拡張符号を取得
     *  \return     拡張符号。保持していない場合はCode::Ignore。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr Code GetExtendCode() const noexcept
    {
        return _extCode;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      符号の要素数を取得
     *  \return     符号の要素数。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr size_t GetSize() const noexcept
    {
        // 無効なら0
        if (!IsValid())
        {
            return 0;
        }
        // 拡張符号があるなら2
        else if (HasExtendCode())
        {
            return 2;
        }

        return 1;    // それ以外は1
    }

private:
    Code _indexCode{Code::InvalidIndex};
    Code _extCode{Code::InvalidIndex};
};
}    // namespace MGL::ICF

#endif    // INCGUARD_MGL_ICF_INDEX_CODE_H_1786431459

// vim: et ts=4 sw=4 sts=4
