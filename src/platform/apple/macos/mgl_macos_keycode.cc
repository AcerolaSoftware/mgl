// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_macos_keycode.cc
 *  \brief      MGL macOS用キーコード変換
 *  \date       Since: December 27, 2020. 18:55:49 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/platform/apple/macos/mgl_macos_keycode.h>
#if defined(MGL_TARGET_MACOS)

#include <Carbon/Carbon.h>

namespace MGL::Platform::MacOS
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      macOSのキーコードからMGLのキーコードへ変換
 *  \param[in]  macosKeycode    macOSのキーコード
 *  \return     キーコードに対応した
 */
/* ------------------------------------------------------------------------- */
MGL::Input::Keycode ConvertKeycode(unsigned short macosKeycode)
{
    switch (macosKeycode)
    {
        case kVK_ANSI_A:        return Input::Keycode::KeyA;         // A
        case kVK_ANSI_B:        return Input::Keycode::KeyB;         // B
        case kVK_ANSI_C:        return Input::Keycode::KeyC;         // C
        case kVK_ANSI_D:        return Input::Keycode::KeyD;         // D
        case kVK_ANSI_E:        return Input::Keycode::KeyE;         // E
        case kVK_ANSI_F:        return Input::Keycode::KeyF;         // F
        case kVK_ANSI_G:        return Input::Keycode::KeyG;         // G
        case kVK_ANSI_H:        return Input::Keycode::KeyH;         // H
        case kVK_ANSI_I:        return Input::Keycode::KeyI;         // I
        case kVK_ANSI_J:        return Input::Keycode::KeyJ;         // J
        case kVK_ANSI_K:        return Input::Keycode::KeyK;         // K
        case kVK_ANSI_L:        return Input::Keycode::KeyL;         // L
        case kVK_ANSI_M:        return Input::Keycode::KeyM;         // M
        case kVK_ANSI_N:        return Input::Keycode::KeyN;         // N
        case kVK_ANSI_O:        return Input::Keycode::KeyO;         // O
        case kVK_ANSI_P:        return Input::Keycode::KeyP;         // P
        case kVK_ANSI_Q:        return Input::Keycode::KeyQ;         // Q
        case kVK_ANSI_R:        return Input::Keycode::KeyR;         // R
        case kVK_ANSI_S:        return Input::Keycode::KeyS;         // S
        case kVK_ANSI_T:        return Input::Keycode::KeyT;         // T
        case kVK_ANSI_U:        return Input::Keycode::KeyU;         // U
        case kVK_ANSI_V:        return Input::Keycode::KeyV;         // V
        case kVK_ANSI_W:        return Input::Keycode::KeyW;         // W
        case kVK_ANSI_X:        return Input::Keycode::KeyX;         // X
        case kVK_ANSI_Y:        return Input::Keycode::KeyY;         // Y
        case kVK_ANSI_Z:        return Input::Keycode::KeyZ;         // Z
        case kVK_ANSI_1:        return Input::Keycode::Key1;         // 1
        case kVK_ANSI_2:        return Input::Keycode::Key2;         // 2
        case kVK_ANSI_3:        return Input::Keycode::Key3;         // 3
        case kVK_ANSI_4:        return Input::Keycode::Key4;         // 4
        case kVK_ANSI_5:        return Input::Keycode::Key5;         // 5
        case kVK_ANSI_6:        return Input::Keycode::Key6;         // 6
        case kVK_ANSI_7:        return Input::Keycode::Key7;         // 7
        case kVK_ANSI_8:        return Input::Keycode::Key8;         // 8
        case kVK_ANSI_9:        return Input::Keycode::Key9;         // 9
        case kVK_ANSI_0:        return Input::Keycode::Key0;         // 0
        case kVK_Return:        return Input::Keycode::Return;       // Return or Enter
        case kVK_Escape:        return Input::Keycode::Escape;       // Escape
        case kVK_Delete:        return Input::Keycode::Backspace;    // Backspace
        case kVK_Tab:           return Input::Keycode::Tab;          // Tab
        case kVK_Space:         return Input::Keycode::Space;        // Space
        case kVK_F1:            return Input::Keycode::F1;           // F1
        case kVK_F2:            return Input::Keycode::F2;           // F2
        case kVK_F3:            return Input::Keycode::F3;           // F3
        case kVK_F4:            return Input::Keycode::F4;           // F4
        case kVK_F5:            return Input::Keycode::F5;           // F5
        case kVK_F6:            return Input::Keycode::F6;           // F6
        case kVK_F7:            return Input::Keycode::F7;           // F7
        case kVK_F8:            return Input::Keycode::F8;           // F8
        case kVK_F9:            return Input::Keycode::F9;           // F9
        case kVK_F10:           return Input::Keycode::F10;          // F10
        case kVK_F11:           return Input::Keycode::F11;          // F11
        case kVK_F12:           return Input::Keycode::F12;          // F12
        case kVK_ForwardDelete: return Input::Keycode::Delete;       // Delete
        case kVK_RightArrow:    return Input::Keycode::Right;        // →
        case kVK_LeftArrow:     return Input::Keycode::Left;         // ←
        case kVK_DownArrow:     return Input::Keycode::Down;         // ↓
        case kVK_UpArrow:       return Input::Keycode::Up;           // ↑
        case kVK_Control:       return Input::Keycode::LeftControl;  // 左Ctrl
        case kVK_Shift:         return Input::Keycode::LeftShift;    // 左Shift
        case kVK_Option:        return Input::Keycode::LeftAlt;      // 左Option or 左Alt
        case kVK_Command:       return Input::Keycode::LeftGUI;      // 左Command or 左Windows
        case kVK_RightControl:  return Input::Keycode::RightControl; // 右Ctrl
        case kVK_RightShift:    return Input::Keycode::RightShift;   // 右Shift
        case kVK_RightOption:   return Input::Keycode::RightAlt;     // 右Option or 右Alt
        case kVK_RightCommand:  return Input::Keycode::RightGUI;     // 右Command or 右Windows

        default:
            break;
    }
    
    return Input::Keycode::Invalid;
}

}   // namespace MGL::Platform::MacOS

#endif  // MGL_TARGET_MACOS

// vim: et ts=4 sw=4 sts=4
