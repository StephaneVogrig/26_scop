/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Input.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 00:44:58 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/20 19:41:46 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Input.hpp"

void Input::endFrame()
{
    constexpr std::uint8_t stableMask = static_cast<std::uint8_t>(~(Pressed | Released | Repeat));

    for (std::uint8_t& state : _keys)
    {
        state &= stableMask;
    }

    for (std::uint8_t& state : _mouseButtons)
    {
        state &= stableMask;
    }

    _mouseDeltaX = 0.0;
    _mouseDeltaY = 0.0;
    _scrollDeltaX = 0.0;
    _scrollDeltaY = 0.0;
}

void Input::reset()
{
    _keys.fill(0);
    _mouseButtons.fill(0);
    _mouseX = 0.0;
    _mouseY = 0.0;
    _mouseDeltaX = 0.0;
    _mouseDeltaY = 0.0;
    _scrollDeltaX = 0.0;
    _scrollDeltaY = 0.0;
    _mouseInitialized = false;
}

// --------------- Keyboard ---------------------

bool Input::isValidKey(int key)
{
    return (key >= 0) && (key < MAX_KEYS);
}

void Input::onKeyEvent(int key, int action)
{
    if (!isValidKey(key))
    {
        return;
    }

    std::uint8_t& state = _keys[static_cast<std::size_t>(key)];

    if (action == GLFW_PRESS)
    {
        state = static_cast<std::uint8_t>(state | Pressed | Down);
    }
    else if (action == GLFW_REPEAT)
    {
        state = static_cast<std::uint8_t>(state | Repeat);
    }
    else if (action == GLFW_RELEASE)
    {
        state = static_cast<std::uint8_t>((state & ~Down) | Released);
    }
}

bool Input::isKeyState(int key, KeyState state) const
{
    if (!isValidKey(key))
    {
        return false;
    }
    return (_keys[static_cast<std::size_t>(key)] & state) != 0;
}

bool Input::isKeyDown(int key) const
{
    return isKeyState(key, Down);
}

bool Input::isKeyPressed(int key) const
{
    return isKeyState(key, Pressed);
}

bool Input::isKeyReleased(int key) const
{
    return isKeyState(key, Released);
}

bool Input::isKeyRepeat(int key) const
{
    return isKeyState(key, Repeat);
}

// ---------------- mouse -----------------

bool Input::isValidMouseButton(int button)
{
    return (button >= 0) && (button < MAX_MOUSE_BUTTONS);
}

void Input::onMouseMove(double x, double y)
{
    if (_mouseInitialized)
    {
        _mouseDeltaX += x - _mouseX;
        _mouseDeltaY += _mouseY - y;
    }
    else
    {
        _mouseInitialized = true;
    }
    _mouseX = x;
    _mouseY = y;
}

void Input::onMouseButton(int button, int action)
{
    if (!isValidMouseButton(button))
    {
        return;
    }

    std::uint8_t& state = _mouseButtons[static_cast<std::size_t>(button)];

    if (action == GLFW_PRESS)
    {
        state = static_cast<std::uint8_t>(state | Pressed | Down);
    }
    else if (action == GLFW_RELEASE)
    {
        state = static_cast<std::uint8_t>((state & ~Down) | Released);
    }
}

void Input::onMouseScroll(double xOffset, double yOffset)
{
    _scrollDeltaX += xOffset;
    _scrollDeltaY += yOffset;
}


bool Input::isMouseButtonState(int button, KeyState state) const
{
    if (!isValidMouseButton(button))
    {
        return false;
    }
    return (_mouseButtons[static_cast<std::size_t>(button)] & state) != 0;
}

bool Input::isMouseButtonDown(int button) const
{
    return isMouseButtonState(button, Down);
}

bool Input::isMouseButtonPressed(int button) const
{
    return isMouseButtonState(button, Pressed);
}

bool Input::isMouseButtonReleased(int button) const
{
    return isMouseButtonState(button, Released);
}

bool Input::isMouseMoved() const
{
    return (_mouseDeltaX != 0.0) || (_mouseDeltaY != 0.0);
}

bool Input::isMouseScrolled() const
{
    return (_scrollDeltaX != 0.0) || (_scrollDeltaY != 0.0);
}

double Input::mouseX() const
{
    return _mouseX;
}

double Input::mouseY() const
{
    return _mouseY;
}

double Input::mouseDeltaX() const
{
    return _mouseDeltaX;
}

double Input::mouseDeltaY() const
{
    return _mouseDeltaY;
}

double Input::scrollDeltaX() const
{
    return _scrollDeltaX;
}

double Input::scrollDeltaY() const
{
    return _scrollDeltaY;
}

void Input::resetMousePosition()
{
    _mouseInitialized = false;
}
