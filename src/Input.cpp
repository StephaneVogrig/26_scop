/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Input.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig < svogrig@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 00:44:58 by svogrig           #+#    #+#             */
/*   Updated: 2026/11/25 13:25:15 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Input.hpp"

bool Input::isValidKey(int key)
{
    return (key >= 0) && (key < MAX_KEYS);
}

void Input::endFrame()
{
    constexpr std::uint8_t stableKeyMask = static_cast<std::uint8_t>(~(Pressed | Released | Repeat));

    for (std::uint8_t& state : _keys)
    {
        state &= stableKeyMask;
    }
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

void Input::reset()
{
    _keys.fill(0);
}
