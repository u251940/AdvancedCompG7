#include "intersectionshader.h"
#include "../core/utils.h"

IntersectionShader::IntersectionShader() :
    hitColor(Vector3D(1, 0, 0))
{ }

IntersectionShader::IntersectionShader(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{ }

Vector3D IntersectionShader::computeColor(const Ray &r, const std::vector<Shape*> &objList, const std::vector<LightSource*> &lsList) const
{
    //(FILL..)
        
    //if..

    //else...

    //for (int i = 0; i < objList.size(); i++) {
    //    if (objList.at(i)->rayIntersectP(r)) return Vector3D(1.0, 0.0, 0.0);
    //}

    // TASK 2 --------
    // This if is only entered for certain pixels
    if (Utils::hasIntersection(r, objList)) //Checks if there's an intersection with the ray and the list of objects
        return Vector3D(0.0, 1.0, 0.0);

    // -------------------
    // 

    //-----------------------------------------

    //Both return but they affect different pixels
    return bgColor;
}
