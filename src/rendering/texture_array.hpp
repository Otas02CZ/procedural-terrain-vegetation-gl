// FILE: texture_array.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Creates and manages a texture array, combining multiple textures.

#pragma once

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include <glad/gl.h>
#include <stb_image.h>

namespace rendering {

class TextureArray {
    public:
        // color paths for albedo or normals - (s)RGB8
        // optional alpha paths for height (displacement)
        // diffuse and height then can be combined in a single texture of RGBA
        // normal map will stay without alpha
        // path order must match if used both
        TextureArray(const std::vector<std::string>& colorPaths, const std::vector<std::string>& alphaPaths, bool srgb);
        ~TextureArray();
        TextureArray(const TextureArray&) = delete;
        TextureArray& operator=(const TextureArray&) = delete;

        void bind(unsigned int unit) const;
    
    private:
        unsigned int id = 0;
        int width = 0;
        int height = 0;

        static constexpr float ANISOTROPY = 8.0f;

        unsigned char* loadImage(const std::string& path, int channels);
        // loads image on given path to textureData alpha channel
        void loadAlpha(const std::string& path, unsigned char* textureData);
};

}
