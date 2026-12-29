#include <ethyn/input/input.h>

#include <utility>

#include <raylib.h>

#include "core/require_window.h"
#include "input/input_events.h"
#include "input/key_codes.h"

namespace ethyn
{
    namespace
    {
        Cursor hiddenCursor = Cursor::Hidden;

        Cursor currentCursor() { return IsCursorHidden() ? hiddenCursor : Cursor::Visible; }

        void eraseLastCharacter(std::string& text)
        {
            const auto continuesCharacter = [](char byte) { return (byte & 0xC0) == 0x80; };   // UTF-8

            while (!text.empty() && continuesCharacter(text.back())) text.pop_back();
            if (!text.empty()) text.pop_back();
        }
    }

    bool Input::isPressing(Key key)
    {
        return isDown(std::to_underlying(key));
    }

    bool Input::hasPressed(Key key)
    {
        return InputEvents::current().pressedKeys[std::to_underlying(key)];
    }

    bool Input::hasReleased(Key key)
    {
        return InputEvents::current().releasedKeys[std::to_underlying(key)];
    }

    Vector2 Input::mousePosition()
    {
        const ::Vector2 position = GetMousePosition();
        return { position.x, position.y };
    }

    Vector2 Input::mouseMovement() { return InputEvents::current().mouseMovement; }
    float Input::mouseScroll() { return InputEvents::current().mouseScroll; }

    void Input::setCursor(Cursor cursor)
    {
        requireWindow("Input");
        if (cursor == currentCursor()) return;

        if (currentCursor() == Cursor::Locked) EnableCursor();
        switch (cursor)
        {
            case Cursor::Visible: ShowCursor(); return;
            case Cursor::Hidden:  HideCursor(); break;
            case Cursor::Locked:  DisableCursor(); break;
        }
        hiddenCursor = cursor;
    }

    const std::string& Input::typedText()
    {
        return InputEvents::current().typedText;
    }

    void Input::typeInto(std::string& text)
    {
        const InputEvents& events = InputEvents::current();
        for (int i = 0; i < events.erasedCharacters; ++i) eraseLastCharacter(text);
        text += events.typedText;
    }
}
