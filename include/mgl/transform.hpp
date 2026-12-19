/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transform.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 03:27:09 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 06:18:09 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MGL_TRANSFORM_HPP
# define MGL_TRANSFORM_HPP

# include <cmath>
# include "mgl/vec3.hpp"
# include "mgl/mat4.hpp"

namespace mgl
{
    inline constexpr float pi = 3.14159265358979323846f;
    inline constexpr float deg_to_rad = pi / 180.0f;
    inline constexpr float rad_to_deg = 180.0f / pi;

    constexpr float radians(float deg)
    {
        return deg * deg_to_rad;
    }

    constexpr float degrees(float rad)
    {
        return rad * rad_to_deg;
    }

    inline mat4 translate(const mat4& m, const vec3& v)
    {
        mat4 t(1.0f);
        // Colonne 4 (indices 12, 13, 14) in column-major
        t.m[12] = v.x;
        t.m[13] = v.y;
        t.m[14] = v.z;
        return m * t;
    }

    inline mat4 rotate(const mat4& m, float angle_radians, const vec3& axis)
    {
        vec3 a = normalize(axis);
        float co = std::cos(angle_radians);
        float si = std::sin(angle_radians);
        float one_minus_co = 1.0f - co;

        // Rodrigues' rotation matrix in column-major :
        // Colonne 0 (indices 0, 1, 2)
        // Colonne 1 (indices 4, 5, 6)
        // Colonne 2 (indices 8, 9, 10)
        mat4 r(1.0f);
        r.m[0]  = co + a.x * a.x * one_minus_co;
        r.m[1]  = a.y * a.x * one_minus_co + a.z * si;
        r.m[2]  = a.z * a.x * one_minus_co - a.y * si;

        r.m[4]  = a.x * a.y * one_minus_co - a.z * si;
        r.m[5]  = co + a.y * a.y * one_minus_co;
        r.m[6]  = a.z * a.y * one_minus_co + a.x * si;

        r.m[8]  = a.x * a.z * one_minus_co + a.y * si;
        r.m[9]  = a.y * a.z * one_minus_co - a.x * si;
        r.m[10] = co + a.z * a.z * one_minus_co;

        return m * r;
    }

    inline mat4 scale(const mat4& m, const vec3& v)
    {
        mat4 s(1.0f);
        s.m[0]  = v.x;
        s.m[5]  = v.y;
        s.m[10] = v.z;
        return m * s;
    }

    // fovy en radians. Convention glm par défaut : main droite, z clip dans [-1, 1].
    inline mat4 perspective(float fovy, float aspect, float near, float far)
    {
        const float t = std::tan(fovy * 0.5f);

        mat4 res(0.0f);
        res.m[0]  = 1.0f / (aspect * t);
        res.m[5]  = 1.0f / t;
        res.m[10] = -(far + near) / (far - near);
        res.m[11] = -1.0f;
        res.m[14] = -(2.0f * far * near) / (far - near);
        return res;
    }

    // Même convention que glm::lookAt (main droite, la caméra regarde vers -z).
    inline mat4 lookAt(const vec3& eye, const vec3& center, const vec3& up)
    {
        const vec3 f = normalize(center - eye);
        const vec3 s = normalize(cross(f, up));
        const vec3 u = cross(s, f);

        mat4 res(1.0f);
        res.m[0] = s.x;  res.m[4] = s.y;  res.m[8]  = s.z;
        res.m[1] = u.x;  res.m[5] = u.y;  res.m[9]  = u.z;
        res.m[2] = -f.x; res.m[6] = -f.y; res.m[10] = -f.z;
        res.m[12] = -dot(s, eye);
        res.m[13] = -dot(u, eye);
        res.m[14] =  dot(f, eye);
        return res;
    }

}

#endif
