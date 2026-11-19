// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_raw_ptr.h
 *  \brief      MGL 生のポインタを扱うためのラッパークラス
 *  \date       Since: August 14, 2026. 22:24:14 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_RAW_PTR_H_1786713854
#define INCGUARD_MGL_RAW_PTR_H_1786713854

#include <cstdlib>

namespace MGL
{
//! 生のポインタを扱うためのラッパークラス
template <class T>
class RawPtr
{
public:
    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     */
    /* ------------------------------------------------------------------------- */
    constexpr RawPtr() noexcept = default;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     *  \param[in]  pointer     扱うポインタ
     *  \param[in]  size        アクセス可能な要素数
     */
    /* ------------------------------------------------------------------------- */
    constexpr RawPtr(const T *pointer, size_t size) noexcept
        : _ptr(pointer)
        , _size(size)
    {
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      先頭アドレスを取得
     *  \return     先頭アドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr T *Top() noexcept
    {
        return _ptr;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      アクセス可能な要素数を取得
     *  \return     アクセス可能な要素数
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr size_t GetSize() const noexcept
    {
        if (_ptr == nullptr)
        {
            return 0;
        }

        return _size;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      保持しているポインタがNULLであるかを取得
     *  \retval     true    ポインタがNULL
     *  \retval     false   非NULLのポインタを保持
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr bool IsNull() const noexcept
    {
        return _ptr == nullptr || _size == 0;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      ポインタの有効性を取得
     *  \retval     true    有効
     *  \retval     false   無効
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr bool IsValid() const noexcept
    {
        return !IsNull();
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      要素のポインタを取得
     *  \param[in]  index   要素のインデックス
     *  \return     インデックスに対応した要素のアドレス。範囲外の場合はnullptr。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr T *Get(size_t index) noexcept
    {
        if (index >= _size || _ptr == nullptr)
        {
            return nullptr;
        }

        return &_ptr[index];
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      要素のポインタを取得（const版）
     *  \param[in]  index   要素のインデックス
     *  \return     インデックスに対応した要素のアドレス。範囲外の場合はnullptr。
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr const T *Get(size_t index) const noexcept
    {
        if (index >= _size || _ptr == nullptr)
        {
            return nullptr;
        }

        return &_ptr[index];
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      先頭アドレスを取得（範囲for用）
     *  \return     先頭アドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] friend constexpr const T *begin(RawPtr &rawPtr) noexcept
    {
        return rawPtr._ptr;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      末尾の次のアドレスを取得（範囲for用）
     *  \return     末尾の次のアドレス
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] friend constexpr const T *end(RawPtr &rawPtr) noexcept
    {
        return &rawPtr._ptr[rawPtr._size];
    }

private:
    const T *_ptr{nullptr};
    size_t _size{0};
};
}    // namespace MGL

#endif    // INCGUARD_MGL_RAW_PTR_H_1786713854

// vim: et ts=4 sw=4 sts=4
