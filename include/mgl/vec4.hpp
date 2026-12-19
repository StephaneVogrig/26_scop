/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec4.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 03:26:54 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 13:31:22 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MGL_VEC4_HPP
# define MGL_VEC4_HPP

namespace mgl
{

    struct vec4
    {
        float x;
        float y;
        float z;
        float w;

        explicit vec4(float scalar = 0.0f) : x(scalar), y(scalar), z(scalar), w(scalar) {}

        vec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}

        vec4 operator+(const vec4& other) const
        {
            return vec4(x + other.x, y + other.y, z + other.z, w + other.w);
        }

        vec4 operator-(const vec4& other) const
        {
            return vec4(x - other.x, y - other.y, z - other.z, w - other.w);
        }

        vec4& operator+=(const vec4& other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            w += other.w;
            return *this;
        }

        vec4& operator-=(const vec4& other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            w -= other.w;
            return *this;
        }

    };

    inline vec4 operator*(const vec4& v, float scalar)
    {
        return vec4(v.x * scalar, v.y * scalar, v.z * scalar, v.w * scalar);
    }

    inline vec4 operator*(float scalar, const vec4& v)
    {
        return v * scalar;
    }

    inline const float* value_ptr(const vec4& vec)
    {
        return &vec.x;
    }

    inline float* value_ptr(vec4& vec)
    {
        return &vec.x;
    }

}

#endif
