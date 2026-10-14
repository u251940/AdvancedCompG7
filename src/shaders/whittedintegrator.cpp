#include "whittedintegrator.h"

#include "../core/utils.h"


WhittedIntegrator::WhittedIntegrator() {
    ambient = 0.0;
}

WhittedIntegrator::WhittedIntegrator(double ambient_, Vector3D bgColor_) :
    Shader(bgColor_), ambient(ambient_)
{ }

Vector3D WhittedIntegrator::computeColor(const Ray &r, const std::vector<Shape*> &objList, const std::vector<LightSource*> &lsList) const
{

    Intersection its;
    Vector3D DirIl;
    Intersection sha; //shadow intersection

    if (Utils::getClosestIntersection(r, objList, its)) {

        //Constants not dependent on the light list
        Vector3D n = its.normal; //normal
        Vector3D wo = (r.o - its.itsPoint).normalized(); //vector: origin to intersectionpoint

        if(its.shape->getMaterial().hasSpecular() == true) {

            Vector3D wr = 2*dot(wo, n)*n - wo;
            Ray *ref = new Ray(its.itsPoint, wr, 0, 0.0001, INFINITY);
            return computeColor(*ref, objList, lsList);

        }

        Vector3D dif = its.shape->getMaterial().getDiffuseReflectance();

        DirIl = dif*ambient;

        for(int s = 0; s < lsList.size(); s++) {

            //Constants related to lights list
            Vector3D z = lsList.at(s)->sampleLightPosition() - its.itsPoint; //vector from intersection point to lightsource
            Vector3D wi = (z).normalized(); //vector from intersection point to lightsource normalized
            Vector3D i = lsList.at(s)->getIntensity(); //Ls intensity
            Ray *ri = new Ray(its.itsPoint, wi, 0, 0.0001, z.length()); //shadow ray


            if(Utils::getClosestIntersection(*ri, objList, sha) == 0){ //Vs(x) = 1 if true
                DirIl += i * its.shape->getMaterial().getReflectance(n, wo, wi) * std::max(0.0, dot(wi, n));
            }
        }
        
        return DirIl;

    }


    else{
        return Vector3D(0.0, 0.0, 0.0); //Black background for non-object areas
    }
}

bool hasTranmission(Ray &r, const std::vector<Shape*>& objList, Vector3D wt) {
    // Get refractive indexes
    Intersection its;
    Utils::getClosestIntersection(r, objList, its); //Store intersection with closest object
    float n1 = its.shape->getMaterial().getIndexOfRefraction();

    //SHOULD CHECK IF INTERSECTION IS INSIDE OR OUTSIDE THE SPHERE

    float n2;

    float ut = n1 / n2;

    Vector3D wo = (r.o - its.itsPoint).normalized(); //vector: origin to intersectionpoint
    Vector3D n = its.normal;

    wt = -ut * wo + n * (ut * dot(n, wo) - sqrt(1 - pow(ut, 2) * (1 - pow(dot(n, wo), 2))));

    return true;
}