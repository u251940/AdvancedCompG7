#ifndef NORMALSHADER_H
#define NORMALSHADER_H

#include "shader.h"

class NormalIntegrator : public Shader
{
public:
    NormalIntegrator();
    NormalIntegrator(Vector3D hitColor, Vector3D bgColor_);

    virtual Vector3D computeColor(const Ray &r,
                             const std::vector<Shape*> &objList,
                             const std::vector<LightSource*> &lsList) const;

    Vector3D hitColor;
};

#endif // NORMALSHADER_H