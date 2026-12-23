// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_control_code.h
 *  \brief      MGL ICF制御符号
 *  \date       Since: August 10, 2026. 22:47:19 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_ICF_CONTROL_CODE_H_1786369639
#define INCGUARD_MGL_ICF_CONTROL_CODE_H_1786369639

#include <mgl/icf/mgl_icf_types.h>

namespace MGL::ICF
{
//! 制御符号ラッパークラス
class ControlCode
{
public:
    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     *  \param[in]  code    ICF符号
     */
    /* ------------------------------------------------------------------------- */
    explicit constexpr ControlCode(Code code) noexcept
        : _code(static_cast<uint16_t>(GetCodeType(code) == CodeType::Control ? code : Code::InvalidControl))
    {
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     *  \param[in]  number      制御番号
     *  \param[in]  argument    引数
     */
    /* ------------------------------------------------------------------------- */
    explicit constexpr ControlCode(ControlNumber number, uint8_t argument = 0) noexcept
        : _code(Make(number, argument))
    {
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      コンストラクタ
     */
    /* ------------------------------------------------------------------------- */
    constexpr ControlCode() noexcept
        : _code(static_cast<uint16_t>(Code::InvalidControl))
    {
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      制御番号と引数を設定
     *  \param[in]  number      制御番号
     *  \param[in]  argument    引数
     */
    /* ------------------------------------------------------------------------- */
    constexpr void Set(ControlNumber number, uint8_t argument = 0) noexcept
    {
        _code = Make(number, argument);
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      引数を設定
     *  \param[in]  argument    引数
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetArgument(uint8_t argument) noexcept
    {
        _code = (_code & 0xFF00u) | argument;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      制御番号を取得
     *  \return     制御番号
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr ControlNumber GetNumber() const noexcept
    {
        return static_cast<ControlNumber>(static_cast<uint8_t>(_code >> 8u) & 0x3Fu);
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      引数を取得
     *  \return     引数
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr uint8_t GetArgument() const noexcept
    {
        return static_cast<uint8_t>(_code & 0xFFu);
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      制御符号を取得
     *  \return     制御符号
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr Code GetCode() const noexcept
    {
        return static_cast<Code>(_code);
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      有効性を取得
     *  \retval     true    有効
     *  \retval     false   無効
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr bool IsValid() const noexcept
    {
        return GetCode() != Code::InvalidControl;
    }

private:
    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      制御番号と引数から符号を生成
     *  \param[in]  number      制御番号
     *  \param[in]  argument    引数
     *  \return     生成された符号
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] static constexpr uint16_t Make(ControlNumber number, uint8_t argument) noexcept
    {
        auto code = static_cast<uint16_t>(Code::ControlCodeStart);
        code |= (static_cast<uint16_t>(number) & 0x3Fu) << 8u;
        code |= argument;
        return code;
    }

    uint16_t _code;
};
}    // namespace MGL::ICF
#endif    // INCGUARD_MGL_ICF_CONTROL_CODE_H_1786369639

// vim: et ts=4 sw=4 sts=4
