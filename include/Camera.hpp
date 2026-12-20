/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Camera.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 19:08:43 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/20 01:47:52 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CAMERA_HPP
# define CAMERA_HPP

# include "mgl/vec3.hpp"
# include "mgl/mat4.hpp"

class Camera
{
    public:

        static constexpr float DefaultYaw      =   0.0f;
        static constexpr float DefaultPitch    =   0.0f;
        static constexpr float DefaultFov      =  45.0f;

        enum class Direction { Forward, Backward, Left, Right, Up, Down };

        explicit Camera( const mgl::vec3& pos = {0.0f, 0.0f, 0.3f},
                float yaw_deg = DefaultYaw,
                float pitch_deg = DefaultPitch);

        mgl::mat4 getViewMatrix() const;
        float getFov() const;

        void setPosition(const mgl::vec3& pos);

        /**
        * @brief Sets the camera orientation to absolute yaw and pitch angles.
        *
        * Unlike rotate(), the values replace the current orientation instead of
        * being added to it. Same conventions as rotate(): right-handed, Y up,
        * yaw 0 = looking toward -Z, yaw > 0 turns right, pitch > 0 looks up.
        *
        * Constraints:
        *  - yaw is wrapped into [-180, 180].
        *  - pitch is clamped to [-89, 89]; out-of-range values are silently
        *    saturated, not rejected.
        *
        * The front/right/up basis is recomputed. The position is unchanged.
        *
        * @param yaw_deg   Absolute yaw, in degrees.
        * @param pitch_deg Absolute pitch, in degrees.
        * @see rotate
        */
        void setOrientation(float yaw_deg, float pitch_deg);

        void move(Direction dir, float distance, bool horizontalOnly = false);

        /**
        * @brief Rotates the camera by the given angular deltas.
        *
        * Both values are relative offsets, expressed in degrees, applied to the
        * current orientation. Mouse sensitivity (pixels -> degrees) and any
        * time scaling must be applied by the caller.
        *
        * Conventions (right-handed, Y up, yaw 0 = looking toward -Z):
        *  - dx > 0 : turns the view to the right (yaw increases).
        *  - dy > 0 : tilts the view upward (pitch increases).
        *
        * Window coordinates have Y pointing down, so a mouse moving up yields
        * a negative raw delta: pass -dy to look up.
        *
        * Constraints:
        *  - yaw is wrapped into [-180, 180] (no limit on cumulative rotation).
        *  - pitch is clamped to [-89, 89] to avoid gimbal flip and a degenerate
        *    cross product with the world up vector.
        *
        * The front/right/up basis is recomputed. The position is unchanged.
        *
        * @param dx Yaw delta, in degrees.
        * @param dy Pitch delta, in degrees.
        */
        void rotate(float dx, float dy);
        void zoom(float offset);

    private:
        mgl::vec3 _position;
        mgl::vec3 _front;
        mgl::vec3 _right;
        mgl::vec3 _up;
        mgl::vec3 _worldUp{0.0f, 1.0f, 0.0f};

        // Yaw convention: 0 = looking down -Z, positive yaw turns right.
        // Kept in [-180, 180].
        float _yaw;
        float _pitch;
        float _fov = DefaultFov;

        void updateVectors();

};

#endif
