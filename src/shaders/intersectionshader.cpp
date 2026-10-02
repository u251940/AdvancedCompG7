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
    //MOVE THIS TO A DEDICATED CLASS IntersectionShader() !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    //Intersection its;
    //Even though this is an empty class, it will be modified within getClosestIntersection()

    //if (Utils::getClosestIntersection(r, objList, its)) {
    //    Vector3D intersection_pos = its.itsPoint; // Get intersection point
    //    Vector3D camera_origin = r.o; // The camera is the origin of the ray

    //    float distance = (r.o - intersection_pos).length(); //Normalize

    //    return Vector3D(0,1.0 - distance/10.0, 0.0); //More intense color based on distance
    //}

    //-----------------------------------------

    //Both return but they affect different pixels
    return bgColor;
}
