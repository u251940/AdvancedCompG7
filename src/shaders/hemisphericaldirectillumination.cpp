#include "hemisphericaldirectillumination.h"

#include "../core/utils.h"


HemisphericalDirect::HemisphericalDirect() :
    Shader(Vector3D(0.0))
{}

HemisphericalDirect::HemisphericalDirect(double ambient_, Vector3D bgColor_) :
    Shader(bgColor_)
{ }

Vector3D HemisphericalDirect::randomDir() {

}

Vector3D HemisphericalDirect::computeColor(const Ray &r, const std::vector<Shape*> &objList, const std::vector<LightSource*> &lsList) const
{

}
