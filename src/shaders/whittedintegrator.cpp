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

        if(its.shape->getMaterial().hasSpecular() == true) { //if mirror

            Vector3D wr = 2*dot(wo, n)*n - wo;
            Ray *ref = new Ray(its.itsPoint, wr, r.depth+1, 0.0001, INFINITY); //Create ray with mirrored direction
            return computeColor(*ref, objList, lsList);

        }

        if (its.shape->getMaterial().hasTransmission() == true) {
            // Compute transmittive refraction by components
            float ut = its.shape->getMaterial().getIndexOfRefraction();

            if (dot(wo, n) < 0.0) {//Less than 90�, ray is entering the sphere 
                // Invert ratio
                ut = 1.0 / ut;
                n = -n; // Invert so that computations line up as if it were coming from the outside of the sphere
            }

            float rad = 1 - pow(ut, 2) * (1 - pow(dot(n, wo), 2));

            // Check if reflection happens from the inside or the outside 

            if (rad < 0) { // Total internal reflection, no tranmission occurs, just return specular color
                Vector3D wr = 2 * dot(wo, n) * n - wo;
                Ray* ref = new Ray(its.itsPoint, wr, r.depth+1, 0.0001, INFINITY); //Create ray with mirrored direction
                return computeColor(*ref, objList, lsList);
            }

            else { // Transmission occurs, get wt
                Vector3D wt = -ut * wo + n * (ut * dot(n, wo) - sqrt(rad));
                Ray* ref_ray = new Ray(its.itsPoint, wt, r.depth + 1); //+1 as it is the second bounce of the original ray r
                return computeColor(*ref_ray, objList, lsList);
            }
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
