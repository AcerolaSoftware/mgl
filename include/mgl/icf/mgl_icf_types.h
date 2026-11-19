// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_types.h
 *  \brief      MGL ICF文字列定義
 *  \date       Since: August 10, 2026. 22:46:18 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_ICF_TYPES_H_1786369578
#define INCGUARD_MGL_ICF_TYPES_H_1786369578

#include <cstdint>

#include <mgl/common/mgl_bit.h>

namespace MGL::ICF
{
//! 制御番号
enum class ControlNumber : uint8_t
{
    Ruby = 0x00,                       //!< ルビ
    FontFace = 0x10,                   //!< 書体変更
    Color = 0x11,                      //!< 色変更
    Reset = 0x1F,                      //!< 変更解除
    SubstituteIndex = 0x20,            //!< 置換設定 - 引数インデックス
    SubstituteDigitNumber = 0x21,      //!< 置換設定 - 数値の桁幅設定
    SubstituteFillCharacter = 0x22,    //!< 置換設定 - 桁幅の埋め文字設定
    SubstituteHexView = 0x23,          //!< 置換設定 - 16進数表示設定
    SubstitutePrecision = 0x24,        //!< 置換設定 - 小数点数の表示精度
    SubstituteFlags = 0x25,            //!< 置換設定 - フラグ情報
    TemporaryCode = 0x3E,              //!< 一時表現符号
    UniqueOperation = 0x3F,            //!< 特殊動作符号
};

//! ルビ制御の引数
enum class RubyArgument : uint8_t
{
    Start = 0,        //!< ルビの開始
    WideStart = 1,    //!< 幅広ルビの開始
    Separator = 2,    //!< ルビの区切り記号
    End = 3,          //!< ルビの終了
};

//! 変更解除制御の引数
enum class ResetArgument : uint8_t
{
    FontFace = 0,    //!< 書体変更の解除
    Color = 1,       //!< 色変更の解除
    All = 0xFF,      //!< 全ての変更を解除
};

//! 一時表現符号の詳細
enum class TemporaryCodeArgument : uint8_t
{
    InvalidIndex = 0x00,      //!< 無効なインデックス
    InvalidControl = 0x01,    //!< 無効な制御符号
    Ignore = 0x02,            //!< 無視
};

//! 特殊動作符号の詳細
enum class UniqueOperationArgument : uint8_t
{
    NewLine = 0x00,       //!< 改行
    Substitute = 0x01,    //!< 置換
    EndOfText = 0xFF,     //!< テキストの終端
};

//! 置換設定のビットフラグのレイアウト
enum class SubstituteFlagLayout : uint8_t
{
    PlusSign = 0,         //!< ＋記号の表示
    ShowSeparator = 1,    //!< 区切り文字の表示
    SkipAutoIndex = 2,    //!< 自動インデックスのスキップ
};

//! 置換設定のビットフラグ
using SubstituteFlags = EnumBitFlags<SubstituteFlagLayout, uint8_t>;

// 制御符号を生成するためのマクロ
// Note:
//  Codeを宣言する前ではMakeControlCode()を定義できないためマクロで代替する。
//  マクロはこのヘッダ内でundefして非公開にする。
#define MGL_MAKE_ICF_CONTROL_CODE(number, argument) (((static_cast<uint16_t>(number) & 0x3Fu) << 8u) | static_cast<uint8_t>(argument) | 0xC000u)

//! インデックス文字
enum class Code : uint16_t
{
    // 開始・終了位置
    IndexCodeStart = 0,           //!< インデックス符号の開始位置
    IndexCodeEnd = 0x7FFF,        //!< インデックス符号の終了位置
    ExtendCodeStart = 0x8000,     //!< 拡張符号の開始位置
    ExtendCodeEnd = 0xBFFF,       //!< 拡張符号の終了位置
    ControlCodeStart = 0xC000,    //!< 制御符号の開始位置
    ControlCodeEnd = 0xFFFF,      //!< 制御符号の終了位置

    // 変更解除
    ResetFontFace = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::Reset, ResetArgument::FontFace),    //!< 書体の変更解除
    ResetColor = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::Reset, ResetArgument::Color),          //!< 色の変更解除
    ResetAll = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::Reset, ResetArgument::All),              //!< 全ての変更解除

    // ルビ関連
    RubyStart = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::Ruby, RubyArgument::Start),            //!< ルビの開始
    WideRubyStart = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::Ruby, RubyArgument::WideStart),    //!< 幅広ルビの開始
    RubySeparator = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::Ruby, RubyArgument::Separator),    //!< ルビの区切り記号
    RubyEnd = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::Ruby, RubyArgument::End),                //!< ルビの終了

    // 一時表現符号
    InvalidIndex = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::TemporaryCode, TemporaryCodeArgument::InvalidIndex),        //!< 無効なインデックス
    InvalidControl = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::TemporaryCode, TemporaryCodeArgument::InvalidControl),    //!< 無効な制御符号
    Ignore = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::TemporaryCode, TemporaryCodeArgument::Ignore),                    //!< 無視

    // 特殊制御符号
    NewLine = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::UniqueOperation, UniqueOperationArgument::NewLine),          //!< 改行
    Substitute = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::UniqueOperation, UniqueOperationArgument::Substitute),    //!< 置換
    EndOfText = MGL_MAKE_ICF_CONTROL_CODE(ControlNumber::UniqueOperation, UniqueOperationArgument::EndOfText),      //!< テキストの終端
};

//! 符号の種類
enum class CodeType : uint8_t
{
    Index,      //!< インデックス符号
    Extend,     //!< 拡張符号
    Control,    //!< 制御符号
};

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      符号の種類を取得
 *  \param[in]  code    符号
 *  \return     符号の種類
 */
/* ------------------------------------------------------------------------- */
constexpr CodeType GetCodeType(Code code) noexcept
{
    // 16ビットのうち上位2ビットがヘッダ
    const auto header = static_cast<uint16_t>(code) >> 14u;

    // ヘッダが0b10なら拡張符号
    if (header == 0b10)
    {
        return CodeType::Extend;
    }

    // ヘッダが0b11なら制御符号
    if (header == 0b11)
    {
        return CodeType::Control;
    }

    // それ以外はインデックス符号
    return CodeType::Index;
}

//! 書体変更の引数
enum class FaceType : uint8_t
{
    Normal = 0,
    Ruby = 1,
    Bold = 2,
    Italic = 3,
};
}    // namespace MGL::ICF

// MGL_MAKE_ICF_CONTROL_CODEマクロは外部から使用されたくないため削除する
#undef MGL_MAKE_ICF_CONTROL_CODE

#endif    // INCGUARD_MGL_ICF_TYPES_H_1786369578

// vim: et ts=4 sw=4 sts=4
