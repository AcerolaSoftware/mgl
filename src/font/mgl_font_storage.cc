// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_storage.cc
 *  \brief      MGL フォントストレージ
 *  \date       Since: August 2, 2026. 3:14:55 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/font/mgl_font_storage.h>

namespace MGL::Font
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      インスタンスの取得
 *  \return     インスタンスの参照
 */
/* ------------------------------------------------------------------------- */
STL::unique_ptr<FontStorage> &FontStorage::GetInstanceRef() noexcept
{
    static STL::unique_ptr<FontStorage> sInstance = nullptr;
    return sInstance;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          フォントリソースの登録
 *  \param[in]      key         フォントキー
 *  \param[in,out]  resource    追加するフォントリソース
 *  \param[in,out]  renderer    追加するフォントレンダラ
 */
/* ------------------------------------------------------------------------- */
bool FontStorage::Register(FontKey key, UniquePtr<IResource> &resource, UniquePtr<IRenderer> &renderer) noexcept
{
    // 既にキーが使用済みであれば失敗
    if (Get(key) != nullptr)
    {
        return false;
    }

    auto instance = std::make_shared<Instance>();

    instance->resource = std::move(resource);
    instance->renderer = std::move(renderer);

    const std::scoped_lock lock(_mutex);
    _instances.emplace(key, instance);

    return true;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントリソースの取得
 *  \param[in]  key     フォントキー
 *  \return     キーに対応したフォントリソース。見つからない場合はnullptr。
 */
/* ------------------------------------------------------------------------- */
SharedInstancePtr FontStorage::Get(FontKey key) noexcept
{
    const std::scoped_lock lock(_mutex);

    const auto it = _instances.find(key);
    if (it == _instances.end())
    {
        return {};
    }

    return it->second;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントリソースの登録解除
 *  \param[in]  key     フォントキー
 *  \retval     true    成功
 *  \retval     false   失敗
 */
/* ------------------------------------------------------------------------- */
bool FontStorage::Unregister(FontKey key) noexcept
{
    const std::scoped_lock lock(_mutex);

    const auto it = _instances.find(key);
    if (it == _instances.end())
    {
        return false;
    }

    _instances.erase(it);

    return true;
}
}    // namespace MGL::Font

// vim: et ts=4 sw=4 sts=4
