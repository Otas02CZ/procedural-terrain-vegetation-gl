

#include <vector>
#include <cstdint>
#include <algorithm>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <FastNoiseLite.h>

using namespace std;
using namespace glm;


struct TerrainVertex {
    vec3 position;
    vec3 normal;
};

class BasicTerrain {
    public:
        BasicTerrain(int width, int depth, float minHeight, float maxHeight, float spacing);
        vector<TerrainVertex> getVertices();
        vector<uint32_t> getIndices();

    private:
        int width;
        int depth;
        vector<float> heightmap;
        vector<TerrainVertex> vertices;
        vector<uint32_t> indices;

        void setHeight(int x, int z, float value);
        float getHeight(int x, int z);
        float getHeightClamp(int x, int z);


        void generateHeightmap(float spacing, float minHeight, float maxHeight);

};
