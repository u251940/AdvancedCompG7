#include "mirror.h"

#include <iostream>

Mirror::Mirror()
{ }

Mirror::Mirror(Vector3D Ke_, Vector3D rho_d_):
Ke(Ke_), rho_d(rho_d_){}

Vector3D Mirror::getReflectance(const Vector3D& n, const Vector3D& wo,
    const Vector3D& wi) const {
    std::cout << "Warning! Calling \"Material::getReflectance()\" for a mirror material"
              << std::endl;

    return  -1;
};

double Mirror::getIndexOfRefraction() const
{
    std::cout << "Warning! Calling \"Material::getIndexOfRefraction()\" for a mirror material"
              << std::endl;

    return -1;
}


Vector3D Mirror::getEmissiveRadiance() const
{
    std::cout << "Warning! Calling \"Material::getEmissiveRadiance()\" for a mirror material"
        << std::endl;

    return -1;
}


Vector3D Mirror::getDiffuseReflectance() const
{
    std::cout << "Warning! Calling \"Material::getDiffuseReflectance()\" for a mirror material"
              << std::endl;

    return -1;
}
