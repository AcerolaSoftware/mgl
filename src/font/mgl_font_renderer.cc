// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_renderer.cc
 *  \brief      MGL フォントレンダラ
 *  \date       Since: September 6, 2026. 23:29:41 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/font/mgl_font_renderer.h>

#include <mgl/font/mgl_font_storage.h>

namespace MGL::Font
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      コンストラクタ
 *  \param[in]  key     フォントキー
 */
/* ------------------------------------------------------------------------- */
Renderer::Renderer(FontKey key) noexcept
    : _key(key)
{
    auto &storage = FontStorage::GetInstance();

    _instance = storage.Get(key);
    _isValid = static_cast<bool>(_instance);
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      文字の表示 (UTF-8版)
 *  \param[in]  text    表示する文字
 *  \param[in]  args    フォーマット引数
 */
/* ------------------------------------------------------------------------- */
void Renderer::Print(const char *text, const Text::FormatArgs &args) noexcept
{
    if (!_isValid)
    {
        return;
    }

    _instance->renderer->Print(
        _options,
        *_instance->resource.Get(),
        text,
        args);

    if (_isOnceLimit)
    {
        _options.limitCount = -1;
        _isOnceLimit = false;
    }
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      文字の表示 (ICF版)
 *  \param[in]  text    表示する文字
 *  \param[in]  args    フォーマット引数
 */
/* ------------------------------------------------------------------------- */
void Renderer::Print(const ICF::StringView &text, const Text::FormatArgs &args) noexcept
{
    if (!_isValid)
    {
        return;
    }

    _instance->renderer->Print(
        _options,
        *_instance->resource.Get(),
        text,
        args);

    if (_isOnceLimit)
    {
        _options.limitCount = -1;
        _isOnceLimit = false;
    }
}
}    // namespace MGL::Font

// vim: et ts=4 sw=4 sts=4
