// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_string_view.h
 *  \brief      MGL ICF文字列ビュー
 *  \date       Since: August 12, 2026. 1:52:40 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_ICF_STRING_VIEW_H_1786467160
#define INCGUARD_MGL_ICF_STRING_VIEW_H_1786467160

#include <mgl/icf/mgl_icf_index_code.h>
#include <mgl/icf/mgl_icf_types.h>

namespace MGL::ICF
{
//! ICF文字列ビュークラス
class StringView
{
public:
    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     */
    /* ------------------------------------------------------------------------- */
    constexpr StringView() noexcept = default;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     *  \param[in]  codeArray   符号配列の先頭アドレス
     *  \param[in]  size        配列の要素数
     */
    /* ------------------------------------------------------------------------- */
    constexpr StringView(const Code *codeArray, size_t size) noexcept
        : _ptr(codeArray)
        , _size(size)
    {
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      添字による要素の取得
     *  \param[in]  index       取得する要素のインデックス
     *  \return     インデックスに対応した要素の参照。範囲外の場合は無効値。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr const Code &operator[](size_t index) const noexcept
    {
        return Get(index);
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      添字による要素の取得
     *  \param[in]  index       取得する要素のインデックス
     *  \return     インデックスに対応した要素の参照。範囲外の場合は無効値。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr const Code &Get(size_t index) const noexcept
    {
        if (index >= _size)
        {
            return kOutOfRangeCode;
        }

        return _ptr[index];
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      要素数の取得
     *  \return     要素数
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr size_t GetSize() const noexcept
    {
        return _size;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      内容が空であるかを取得
     *  \retval     true    内容が空
     *  \retval     false   内容は空ではない
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr bool IsEmpty() const noexcept
    {
        return _size == 0;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      指定インデックスからインデックス符号と拡張符号をペアで取得
     *  \param[in]  index   ペアの先頭インデックス
     *  \return     インテックス符号のラッパークラス（拡張符号とのペア）
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr IndexCode GetIndexCode(size_t index) const noexcept
    {
        const auto code = Get(index);
        const auto codeType = GetCodeType(code);

        // 指定インデックスがインデックス符号ならそのまま返す
        if (codeType == CodeType::Index)
        {
            return IndexCode(code);
        }
        // 指定インデックスが拡張符号なら次のインデックス符号とペアで返す
        else if (codeType == CodeType::Extend)
        {
            const auto nextCode = Get(index + 1);
            if (GetCodeType(nextCode) == CodeType::Index)
            {
                return {code, nextCode};
            }
        }

        return {};    // それ以外は失敗
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      符号の検索
     *  \param[in]  target  検索する符号
     *  \param[in]  start   開始インデックス
     *  \return     見つかった場合はそのインデックス。見つからない場合はSIZE_MAX。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr size_t Find(Code target, size_t start) const noexcept
    {
        for (auto offset = start;; offset++)
        {
            const auto code = Get(offset);

            if (target == code)
            {
                return offset;
            }

            if (code == Code::EndOfText)
            {
                break;
            }
        }

        return SIZE_MAX;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      先頭アドレスを取得（範囲for用）
     *  \return     先頭アドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] friend constexpr const Code *begin(const StringView &view) noexcept
    {
        return view._ptr;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      末尾の次のアドレスを取得（範囲for用）
     *  \return     末尾の次のアドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] friend constexpr const Code *end(const StringView &view) noexcept
    {
        return &view._ptr[view._size];
    }

private:
    static constexpr auto kOutOfRangeCode = Code::EndOfText;    //!< 範囲外アクセス時に返す符号

    const Code *_ptr{nullptr};
    size_t _size{0};
};
}    // namespace MGL::ICF

#endif    // INCGUARD_MGL_ICF_STRING_VIEW_H_1786467160

// vim: et ts=4 sw=4 sts=4
