#ifndef WHITTEDINTEGRATOR_H
#define WHITTEDINTEGRATOR_H

#include "shader.h"

#include <cmath>
#include <iostream>


class WhittedIntegrator : public Shader
{
public:
    WhittedIntegrator();
    WhittedIntegrator(double ambient_,  Vector3D bgColor_);

    Vector3D computeColor(const Ray &r,
                             const std::vector<Shape*> &objList,
                             const std::vector<LightSource*> &lsList) const;

    bool hasTransmission(const Ray &r);

private:
    double ambient;
};

#endif // WHITTEDINTEGRATOR_H
