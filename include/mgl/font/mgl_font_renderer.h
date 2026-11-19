// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_renderer.h
 *  \brief      MGL フォントレンダラ
 *  \date       Since: September 6, 2026. 22:38:55 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_RENDERER_H_1788701935
#define INCGUARD_MGL_FONT_RENDERER_H_1788701935

#include <mgl/font/mgl_font_instance.h>

namespace MGL::Font
{
//! MGL フォントレンダラ
class Renderer
{
public:
    Renderer() noexcept = default;
    explicit Renderer(FontKey key) noexcept;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      有効状態を取得
     *  \retval     true    有効
     *  \retval     false   無効
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr bool IsValid() const noexcept
    {
        return _isValid;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      bool型にキャストした際に有効状態を取得
     *  \retval     true    有効
     *  \retval     false   無効
     */
    /* ------------------------------------------------------------------------- */
    explicit operator bool() const noexcept
    {
        return IsValid();
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      有効状態を否定演算子で取得
     *  \retval     true    無効
     *  \retval     false   有効
     */
    /* ------------------------------------------------------------------------- */
    bool operator!() const noexcept
    {
        return !static_cast<bool>(*this);
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      このフォントのキーを取得
     *  \return     フォントキー
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr FontKey GetFontKey() const noexcept
    {
        return _key;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      表示位置の設定
     *  \param[in]  position    設定する表示位置
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetPosition(const Vector2 &position) noexcept
    {
        _options.firstPosition = position;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      表示位置の設定
     *  \param[in]  x   X座標
     *  \param[in]  y   Y座標
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetPosition(float x, float y) noexcept
    {
        _options.firstPosition = {x, y};
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      表示位置の取得
     *  \return     現在の表示位置
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr const Vector2 &GetPosition() const noexcept
    {
        return _options.firstPosition;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      スケール値の設定
     *  \param[in]  scale   設定するスケール値
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetScale(const Vector2 &scale) noexcept
    {
        _options.scale = scale;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      スケール値の設定
     *  \param[in]  scaleX  X方向のスケール値
     *  \param[in]  scaleY  Y方向のスケール値
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetScale(float scaleX, float scaleY) noexcept
    {
        _options.scale.x = scaleX;
        _options.scale.y = scaleY;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      スケール値の設定
     *  \param[in]  scale   スケール値（X,Y共通）
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetScale(float scale) noexcept
    {
        _options.scale.x = _options.scale.y = scale;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      スケール値の取得
     *  \return     現在のスケール値
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr const Vector2 &GetScale() const noexcept
    {
        return _options.scale;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      水平方向の配置情報の設定
     *  \param[in]  alignment  設定する配置情報
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetHorizontalAlignment(Alignment::Horizontal alignment) noexcept
    {
        _options.horizontalAlignment = alignment;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      水平方向の配置情報の取得
     *  \return     現在の配置情報
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr Alignment::Horizontal GetHorizontalAlignment() const noexcept
    {
        return _options.horizontalAlignment;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      マスクカラーの設定
     *  \param[in]  color   設定するマスクカラー
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetMaskColor(const Color &color) noexcept
    {
        _options.maskColor = color;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      マスクカラーの取得
     *  \return     現在のマスクカラー
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr const Color &GetMaskColor() const noexcept
    {
        return _options.maskColor;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      サンプラータイプの設定
     *  \param[in]  samplerType     設定するサンプラータイプ
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetSamplerType(Render::SamplerType samplerType) noexcept
    {
        _options.samplerType = samplerType;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      サンプラータイプの取得
     *  \return     現在のサンプラータイプ
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr Render::SamplerType GetSamplerType() const noexcept
    {
        return _options.samplerType;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      透過値の設定
     *  \param[in]  transparency    透過値(0.0fから1.0f)
     *  \note       マスクカラーのアルファ値に書き込む
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetTransparency(float transparency) noexcept
    {
        _options.maskColor.alpha = transparency;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      透過値の取得
     *  \return     現在の透過値
     *  \note       マスクカラーのアルファ値を返す
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr float GetTransparency() const noexcept
    {
        return _options.maskColor.alpha;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      字間と行間の設定
     *  \param[in]  margin  設定する字間と行間
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetMargin(const Vector2 &margin) noexcept
    {
        _options.margin = margin;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      字間と行間の取得
     *  \return     現在の字間と行間
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr const Vector2 &GetMargin() const noexcept
    {
        return _options.margin;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      表示上限数の設定
     *  \param[in]  limitCount  表示上限数
     *  \param[in]  isOnce      直後のPrint()にのみ適用するかのフラグ
     */
    /* ------------------------------------------------------------------------- */
    constexpr void SetLimits(int32_t limitCount, bool isOnce) noexcept
    {
        _options.limitCount = limitCount;
        _isOnceLimit = isOnce;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      表示上限数をクリア
     */
    /* ------------------------------------------------------------------------- */
    constexpr void ClearLimits() noexcept
    {
        _options.limitCount = -1;
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      表示上限数の取得
     *  \return     表示上限数
     */
    /* ------------------------------------------------------------------------- */
    [[nodiscard]] constexpr int32_t GetLimits() const noexcept
    {
        return _options.limitCount;
    }

    void Print(const char *text, const Text::FormatArgs &args = Text::FormatArgs()) noexcept;
    void Print(const ICF::StringView &text, const Text::FormatArgs &args = Text::FormatArgs()) noexcept;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      文字の表示
     *  \param[in]  text    表示する文字
     *  \param[in]  args    フォーマット引数
     */
    /* ------------------------------------------------------------------------- */
    template <class... Args>
    constexpr void Print(const char *text, const Args &...args) noexcept
    {
        Print(text, {args...});
    }

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      文字の表示
     *  \param[in]  text    表示する文字
     *  \param[in]  args    フォーマット引数
     */
    /* ------------------------------------------------------------------------- */
    template <class... Args>
    constexpr void Print(const ICF::StringView &text, const Args &...args) noexcept
    {
        Print(text, {args...});
    }

private:
    bool _isValid{false};
    FontKey _key{0};
    SharedInstancePtr _instance;
    Options _options;
    bool _isOnceLimit{false};
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_RENDERER_H_1788701935

// vim: et ts=4 sw=4 sts=4
