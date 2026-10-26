#ifndef HEMISPHERICALDIR
#define HEMISPHERICALDIR

#include "shader.h" 

#include <cmath>
#include <iostream>


class HemisphericalDirectShader : public Shader
{
public:
    HemisphericalDirectShader(double ambient_, int spp_);

    Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const;

private:
    int spp;
    double ambient;
};

#endif // HEMISPHERICALDIRECTSHADER_H
