/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Input.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 00:14:34 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/20 19:43:05 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef Input_HPP
# define Input_HPP

# include <array>
# include <cstdint>
# include "loaderGL.hpp"

class Input
{
    public:
        Input() = default;
        ~Input() = default;
        Input(const Input&) = delete;
        Input& operator=(const Input&) = delete;
        Input(Input&&) = delete;
        Input& operator=(Input&&) = delete;

        void endFrame();
        void reset();

        // keyboard
        void onKeyEvent(int key, int action);

        bool isKeyDown(int key) const;
        bool isKeyPressed(int key) const;
        bool isKeyReleased(int key) const;
        bool isKeyRepeat(int key) const;


        // mouse
        void onMouseMove(double x, double y);
        void onMouseButton(int button, int action);
        void onMouseScroll(double xOffset, double yOffset);

        bool isMouseButtonDown(int button) const;
        bool isMouseButtonPressed(int button) const;
        bool isMouseButtonReleased(int button) const;
        bool isMouseMoved() const;
        bool isMouseScrolled() const;

        double mouseX() const;
        double mouseY() const;
        double mouseDeltaX() const;
        double mouseDeltaY() const;
        double scrollDeltaX() const;
        double scrollDeltaY() const;

        void resetMousePosition();

    private:

        enum KeyState : std::uint8_t
        {
            Down        = 1 << 0,
            Pressed     = 1 << 1,
            Released    = 1 << 2,
            Repeat      = 1 << 3
        };

        static constexpr int MAX_KEYS = GLFW_KEY_LAST + 1;
        static constexpr int MAX_MOUSE_BUTTONS =  GLFW_MOUSE_BUTTON_LAST +1;

        std::array<std::uint8_t, MAX_KEYS> _keys{};
        std::array<std::uint8_t, MAX_MOUSE_BUTTONS> _mouseButtons{};

        double _mouseX = 0.0;
        double _mouseY = 0.0;
        double _mouseDeltaX = 0.0;
        double _mouseDeltaY = 0.0;
        double _scrollDeltaX = 0.0;
        double _scrollDeltaY = 0.0;
        bool   _mouseInitialized = false;

        bool isKeyState(int key, KeyState state) const;
        bool isMouseButtonState(int button, KeyState state) const;

        static bool isValidKey(int key);
        static bool isValidMouseButton(int button);
};

#endif
