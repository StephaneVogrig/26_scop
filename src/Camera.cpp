/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Camera.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 20:08:44 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/20 00:55:45 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cmath>
#include <algorithm>
#include "Camera.hpp"
#include "mgl/transform.hpp"

namespace
{
    constexpr float MinPitch            = -89.0f;
    constexpr float MaxPitch            =  89.0f;
    constexpr float MinFov              =  10.0f;
    constexpr float MaxFov              = 110.0f;

    float clampPitch(float pitch_deg)
    {
        return std::clamp(pitch_deg, MinPitch, MaxPitch);
    }

    // Yaw convention: 0 = looking down -Z, positive yaw turns right.
    // Kept in [-180, 180].
    float wrapYaw(float yaw_deg)
    {
        if (yaw_deg >= -180.0f && yaw_deg <= 180.0f)
            return yaw_deg;
        yaw_deg = std::fmod(yaw_deg + 180.0f, 360.0f);
        if (yaw_deg < 0.0f)
            yaw_deg += 360.0f;
        return yaw_deg - 180.0f;
    }
}

Camera::Camera(const mgl::vec3& pos, float yaw_deg, float pitch_deg)
      : _position(pos),
        _yaw(wrapYaw(yaw_deg)),
        _pitch(clampPitch(pitch_deg))
{
    updateVectors();
}

mgl::mat4 Camera::getViewMatrix() const
{
    return mgl::lookAt(_position, _position + _front, _up);
}

float Camera::getFov() const
{
    return _fov;
}

void Camera::setPosition(const mgl::vec3& pos)
{
    _position = pos;
}

void Camera::setOrientation(float yaw_deg, float pitch_deg)
{
    _yaw   = wrapYaw(yaw_deg);
    _pitch = clampPitch(pitch_deg);
    updateVectors();
}

void Camera::move(Direction dir, float distance, bool horizontalOnly)
{
    mgl::vec3 forward = _front;
    if ((dir == Direction::Forward || dir == Direction::Backward)
        && horizontalOnly)
    {
        forward.y = 0.0f;
        if (mgl::length(forward) > 1e-5f)
        {
            forward = mgl::normalize(forward);
        }
    }
    switch (dir)
    {
        case Direction::Forward:    _position += forward  * distance ; break;
        case Direction::Backward:   _position -= forward  * distance ; break;
        case Direction::Left:       _position -= _right   * distance ; break;
        case Direction::Right:      _position += _right   * distance ; break;
        case Direction::Up:         _position += _worldUp * distance ; break;
        case Direction::Down:       _position -= _worldUp * distance ; break;
    }
}

void Camera::rotate(float dx, float dy)
{
    _yaw   = wrapYaw(_yaw + dx);
    _pitch += dy;
    _pitch = clampPitch(_pitch);
    updateVectors();
}

void Camera::zoom(float offset)
{
    _fov = std::clamp(_fov - offset, MinFov, MaxFov);
}

void Camera::updateVectors()
{
    const float yaw_rad = mgl::radians(_yaw);
    const float pitch_rad = mgl::radians(_pitch);

    _front = {
        std::sin(yaw_rad) * std::cos(pitch_rad),
        std::sin(pitch_rad),
        -std::cos(yaw_rad) * std::cos(pitch_rad)

    };
    _front = mgl::normalize(_front);
    _right = mgl::normalize(mgl::cross(_front, _worldUp));
    _up    = mgl::normalize(mgl::cross(_right, _front));
}
