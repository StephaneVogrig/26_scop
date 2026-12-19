/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec3.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 03:27:01 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 13:31:31 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MGL_VEC3_HPP
# define MGL_VEC3_HPP

# include <cmath>

namespace mgl {

    struct vec3
    {
        float x;
        float y;
        float z;

        explicit vec3(float scalar = 0.0f) : x(scalar), y(scalar), z(scalar) {}
        vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

        vec3 operator+(const vec3& other) const
        {
            return vec3(x + other.x, y + other.y, z + other.z);
        }
        vec3 operator-(const vec3& other) const
        {
            return vec3(x - other.x, y - other.y, z - other.z);
        }
        vec3& operator+=(const vec3& other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            return *this;
        }
        vec3& operator-=(const vec3& other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            return *this;
        }
    };

    inline vec3 operator*(const vec3& v, float scalar)
    {
        return vec3(v.x * scalar, v.y * scalar, v.z * scalar);
    }

    inline vec3 operator*(float scalar, const vec3& v)
    {
        return v * scalar;
    }


    inline float dot(const vec3& a, const vec3& b)
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    inline vec3 cross(const vec3& a, const vec3& b)
    {
        return vec3(
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        );
    }

    inline float length(const vec3& v) {
        return std::sqrt(dot(v, v));
    }

    inline vec3 normalize(const vec3& v) {
        float len = length(v);
        return (len > 0.0f) ? (v * (1.0f / len)) : vec3(0.0f);
    }

    inline const float* value_ptr(const vec3& vec)
    {
        return &vec.x;
    }

    inline float* value_ptr(vec3& vec)
    {
        return &vec.x;
    }

}

#endif
