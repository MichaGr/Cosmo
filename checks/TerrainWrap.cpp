#include "Terrain/HeightMap.h"

#include <cmath>
#include <iostream>

int main()
{
    using Terrain::heightAt;
    using Terrain::worldWidth;

    float lo = 0.0f;
    float hi = 0.0f;
    // Include the extra row sampled on either side for central-difference normals.
    for (int i = -worldWidth; i <= worldWidth; ++i)
    {
        for (int edge = -1; edge <= 1; ++edge)
        {
            const float x = heightAt(edge, i);
            const float z = heightAt(i, edge);
            if (!std::isfinite(x) || !std::isfinite(z) ||
                x != heightAt(edge + worldWidth, i) || x != heightAt(edge - worldWidth, i) ||
                z != heightAt(i, edge + worldWidth) || z != heightAt(i, edge - worldWidth))
            {
                std::cerr << "Wrap mismatch at " << i << ", edge offset " << edge << '\n';
                return 1;
            }
            if (x < lo) lo = x;
            if (x > hi) hi = x;
        }
    }
    if (hi - lo < 1.0f)
    {
        std::cerr << "Terrain is flat\n";
        return 1;
    }
    return 0;
}
