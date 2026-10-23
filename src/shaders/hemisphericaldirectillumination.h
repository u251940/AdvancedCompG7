#ifndef HEMISPHERICALDIRECTSHADER_H
#define HEMISPHERICALDIRECTSHADER_H

#include "shader.h" 

class HemisphericalDirectShader : public Shader
{
public:
    HemisphericalDirectShader(double ambient_, int spp_);

    Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const;

    int spp;
    double ambient;
};

#endif // HEMISPHERICALDIRECTSHADER_H
