/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loaderGL.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 14:48:46 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 13:24:45 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GLLOADER_HPP
# define GLLOADER_HPP

# define GLFW_INCLUDE_GLEXT
# include <GLFW/glfw3.h>

inline PFNGLCREATESHADERPROC            pfnglCreateShader;
inline PFNGLSHADERSOURCEPROC            pfnglShaderSource;
inline PFNGLCOMPILESHADERPROC           pfnglCompileShader;
inline PFNGLGETSHADERIVPROC             pfnglGetShaderiv;
inline PFNGLGETSHADERINFOLOGPROC        pfnglGetShaderInfoLog;
inline PFNGLCREATEPROGRAMPROC           pfnglCreateProgram;
inline PFNGLATTACHSHADERPROC            pfnglAttachShader;
inline PFNGLDETACHSHADERPROC            pfnglDetachShader;
inline PFNGLLINKPROGRAMPROC             pfnglLinkProgram;
inline PFNGLGETPROGRAMIVPROC            pfnglGetProgramiv;
inline PFNGLGETPROGRAMINFOLOGPROC       pfnglGetProgramInfoLog;
inline PFNGLDELETESHADERPROC            pfnglDeleteShader;
inline PFNGLGENBUFFERSPROC              pfnglGenBuffers;
inline PFNGLBINDBUFFERPROC              pfnglBindBuffer;
inline PFNGLBUFFERDATAPROC              pfnglBufferData;
inline PFNGLUSEPROGRAMPROC              pfnglUseProgram;
inline PFNGLVERTEXATTRIBPOINTERPROC     pfnglVertexAttribPointer;
inline PFNGLENABLEVERTEXATTRIBARRAYPROC pfnglEnableVertexAttribArray;
inline PFNGLGENVERTEXARRAYSPROC         pfnglGenVertexArrays;
inline PFNGLBINDVERTEXARRAYPROC         pfnglBindVertexArray;
inline PFNGLDELETEVERTEXARRAYSPROC      pfnglDeleteVertexArrays;
inline PFNGLDELETEBUFFERSPROC           pfnglDeleteBuffers;
inline PFNGLDELETEPROGRAMPROC           pfnglDeleteProgram;
inline PFNGLGETUNIFORMLOCATIONPROC      pfnglGetUniformLocation;
inline PFNGLUNIFORM1IPROC               pfnglUniform1i;
inline PFNGLUNIFORM1FPROC               pfnglUniform1f;
inline PFNGLUNIFORM4FPROC               pfnglUniform4f;
inline PFNGLUNIFORM3FVPROC              pfnglUniform3fv;
inline PFNGLUNIFORM4FVPROC              pfnglUniform4fv;
inline PFNGLUNIFORMMATRIX4FVPROC        pfnglUniformMatrix4fv;
inline PFNGLGENERATEMIPMAPPROC          pfnglGenerateMipmap;

# define glGenBuffers               pfnglGenBuffers
# define glBindBuffer               pfnglBindBuffer
# define glBufferData               pfnglBufferData
# define glCreateShader             pfnglCreateShader
# define glShaderSource             pfnglShaderSource
# define glCompileShader            pfnglCompileShader
# define glGetShaderiv              pfnglGetShaderiv
# define glGetShaderInfoLog         pfnglGetShaderInfoLog
# define glCreateProgram            pfnglCreateProgram
# define glAttachShader             pfnglAttachShader
# define glDetachShader             pfnglDetachShader
# define glLinkProgram              pfnglLinkProgram
# define glGetProgramiv             pfnglGetProgramiv
# define glGetProgramInfoLog        pfnglGetProgramInfoLog
# define glDeleteShader             pfnglDeleteShader
# define glUseProgram               pfnglUseProgram
# define glVertexAttribPointer      pfnglVertexAttribPointer
# define glEnableVertexAttribArray  pfnglEnableVertexAttribArray
# define glGenVertexArrays          pfnglGenVertexArrays
# define glBindVertexArray          pfnglBindVertexArray
# define glDeleteVertexArrays       pfnglDeleteVertexArrays
# define glDeleteBuffers            pfnglDeleteBuffers
# define glDeleteProgram            pfnglDeleteProgram
# define glGetUniformLocation       pfnglGetUniformLocation
# define glUniform1i                pfnglUniform1i
# define glUniform1f                pfnglUniform1f
# define glUniform4f                pfnglUniform4f
# define glUniform3fv               pfnglUniform3fv
# define glUniform4fv               pfnglUniform4fv
# define glUniformMatrix4fv         pfnglUniformMatrix4fv
# define glGenerateMipmap           pfnglGenerateMipmap

void loadGLextensions();

#endif
