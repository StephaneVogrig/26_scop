/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mat4.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 03:27:17 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 13:30:58 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MGL_MAT4_HPP
# define MGL_MAT4_HPP

# include "mgl/vec4.hpp"

namespace mgl
{

    struct mat4
    {
        // Stockage column-major : colonne c, ligne r -> m[c * 4 + r]
        float m[16];

        explicit mat4(float diag = 0.0f) : m{}
        {
            m[0] = diag;
            m[5] = diag;
            m[10] = diag;
            m[15] = diag;
        }

    };

    inline mat4 operator*(const mat4& a, const mat4& b)
    {
        mat4 res(0.0f);
        for (int col = 0; col < 4; ++col)
        {
            for (int row = 0; row < 4; ++row)
            {
                float sum = 0.0f;
                for (int k = 0; k < 4; ++k)
                    sum += a.m[k * 4 + row] * b.m[col * 4 + k];
                res.m[col * 4 + row] = sum;
            }
        }
        return res;
    }

    inline vec4 operator*(const mat4& m, const vec4& v)
    {
        return vec4(
            m.m[0]*v.x + m.m[4]*v.y + m.m[8]*v.z  + m.m[12]*v.w,
            m.m[1]*v.x + m.m[5]*v.y + m.m[9]*v.z  + m.m[13]*v.w,
            m.m[2]*v.x + m.m[6]*v.y + m.m[10]*v.z + m.m[14]*v.w,
            m.m[3]*v.x + m.m[7]*v.y + m.m[11]*v.z + m.m[15]*v.w
        );
    }

    inline const float* value_ptr(const mat4& mat)
    {
        return mat.m;
    }

    inline float* value_ptr(mat4& mat)
    {
        return mat.m;
    }

}

#endif
