// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_string.h
 *  \brief      MGL ICF文字列
 *  \date       Since: August 15, 2026. 1:03:22 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_ICF_STRING_H_1786723402
#define INCGUARD_MGL_ICF_STRING_H_1786723402

#include <mgl/icf/mgl_icf_control_code.h>
#include <mgl/icf/mgl_icf_string_view.h>
#include <mgl/mgl_environment.h>
#include <mgl/stl/mgl_stl_containers.h>

namespace MGL::ICF
{
//! ICF文字列クラス
class String
{
public:
    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     *  \param[in]  reserveSize     予約サイズ
     */
    /* ------------------------------------------------------------------------- */
    explicit String(size_t reserveSize = 96) noexcept
    {
        _array.reserve(reserveSize);
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     *  \param[in]  codes   初期化する符号の配列
     */
    /* ------------------------------------------------------------------------- */
    String(const std::initializer_list<Code> &codes) noexcept
        : _array(codes)
        , _view(_array.data(), _array.size())
    {
    }

    bool Append(Code code) noexcept;
    bool Append(const ControlCode &controlCode) noexcept;
    bool Append(const IndexCode &indexCode) noexcept;
    void Append(const String &string) noexcept;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      内容をクリア
     */
    /* ------------------------------------------------------------------------- */
    void Clear() noexcept
    {
        _array.clear();
        RefreshStringView();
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
        return _view.IsEmpty();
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
        return _view.GetIndexCode(index);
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
        return _view.Find(target, start);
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
        return _view[index];
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      要素数の取得
     *  \return     要素数
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr size_t GetSize() const noexcept
    {
        return _view.GetSize();
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      先頭アドレスを取得（範囲for用）
     *  \return     先頭アドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] friend MGL_MAYBE_CONSTEXPR Code *begin(String &string) noexcept
    {
        return &(*string._array.begin());
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      末尾の次のアドレスを取得（範囲for用）
     *  \return     末尾の次のアドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] friend MGL_MAYBE_CONSTEXPR Code *end(String &string) noexcept
    {
        return &(*string._array.end());
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      先頭アドレスをconstで取得（範囲for用）
     *  \return     先頭アドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] friend MGL_MAYBE_CONSTEXPR const Code *begin(const String &string) noexcept
    {
        return &(*string._array.begin());
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      末尾の次のアドレスをconstで取得（範囲for用）
     *  \return     末尾の次のアドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] friend MGL_MAYBE_CONSTEXPR const Code *end(const String &string) noexcept
    {
        return &(*string._array.end());
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      StringView型に変換
     *  \return     StringView型
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr operator StringView() const noexcept
    {
        return _view;
    }

private:
    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      StringViewの更新
     */
    /* ------------------------------------------------------------------------- */
    MGL_MAYBE_CONSTEXPR void RefreshStringView() noexcept
    {
        _view = StringView(_array.data(), _array.size());
    }

    STL::vector<Code> _array;
    StringView _view;
};
}    // namespace MGL::ICF

#endif    // INCGUARD_MGL_ICF_STRING_H_1786723402

// vim: et ts=4 sw=4 sts=4
