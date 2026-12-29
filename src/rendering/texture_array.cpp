// FILE: texture_array.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Creates and manages a texture array, combining multiple textures.

#include "texture_array.hpp"

namespace rendering {

TextureArray::TextureArray(const std::vector<std::string>& colorPaths, const std::vector<std::string>& alphaPaths, bool srgb) {
    // bottom row
    stbi_set_flip_vertically_on_load(true);
    int layers = static_cast<int>(colorPaths.size());

    for (int layer = 0; layer < layers; layer++) {
        unsigned char* textureData = loadImage(colorPaths[layer], 4);
        if (!alphaPaths.empty() && !alphaPaths[layer].empty()) {
            loadAlpha(alphaPaths[layer], textureData);
        }

        // after first one create texture storage
        if (layer == 0) {
            int mipLevels = static_cast<int>(std::log2(std::max(width, height))) + 1;
            glCreateTextures(GL_TEXTURE_2D_ARRAY, 1, &id);
            glTextureStorage3D(id, mipLevels, srgb ? GL_SRGB8_ALPHA8 : GL_RGBA8, width, height, layers);
        }

        glTextureSubImage3D(id, 0, 0, 0, layer, width, height, 1, GL_RGBA, GL_UNSIGNED_BYTE, textureData);
        stbi_image_free(textureData);
    }

    glGenerateTextureMipmap(id);
    glTextureParameteri(id, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTextureParameteri(id, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(id, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(id, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTextureParameterf(id, GL_TEXTURE_MAX_ANISOTROPY, ANISOTROPY);
}

TextureArray::~TextureArray() {
    glDeleteTextures(1, &id);
}

void TextureArray::bind(GLuint unit) const {
    glBindTextureUnit(unit, id);
}

unsigned char* TextureArray::loadImage(const std::string& path, int channels) {
    int imageWidth, imageHeight, fileChannels;
    unsigned char* textureData = stbi_load((RESOURCE_DIR "/textures/" + path).c_str(),
                                    &imageWidth, &imageHeight, &fileChannels, channels);
    
    if (!textureData) {
        throw std::runtime_error("texture not loaded: " + path);
    }

    // layers must have same size
    if (width == 0) { // setup if first
        width = imageWidth;
        height = imageHeight;
    }
    if (imageWidth != width || imageHeight != height) {
        stbi_image_free(textureData);
        throw std::runtime_error("texture has different size: " + path);
    }
    return textureData;
}

void TextureArray::loadAlpha(const std::string& path, unsigned char* textureData) {
    unsigned char* alphaData = loadImage(path, 1);
    int count = width * height;

    // alpha (height) should use full 0 - 255 range
    // must be stretched
    int low = *std::min_element(alphaData, alphaData + count);
    int high = *std::max_element(alphaData, alphaData + count);
    int range = std::max(high - low, 1);
    for (int i = 0; i < count; i++) {
        textureData[i * 4 + 3] = static_cast<unsigned char>((alphaData[i] - low) * 255 / range);
    }

    stbi_image_free(alphaData);
}

}
