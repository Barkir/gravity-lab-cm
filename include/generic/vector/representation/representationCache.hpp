#pragma once

#include "representation.hpp"
#include <stdio.h>
#include <algorithm>
#include <cassert>
#include <memory>
#include <iostream>
#include <unordered_map>

#define DBGDBG

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif
namespace HUIGOVNO {


class RepresentationCache {
private:
    mutable std::unordered_map<RepresentationType, std::unique_ptr<AbstractRepresentation>> cache;
    RepresentationType repr;

public:

    // create a XYZVectorRepresentation by default
    RepresentationCache() : repr(RepresentationType::XYZ) {
        cache[RepresentationType::XYZ] = std::make_unique<XYZVectorRepresentation>();
    }

    explicit RepresentationCache(XYZVectorRepresentation repr_)
        : repr(RepresentationType::XYZ) {
        ON_DEBUG(printf("cache pointer = %p\n", &cache));
        cache[RepresentationType::XYZ] = std::make_unique<XYZVectorRepresentation>(repr_);
    }

    explicit RepresentationCache(PhiVectorRepresentation repr_)
        : repr(RepresentationType::Phi) {
        cache[RepresentationType::Phi] = std::make_unique<PhiVectorRepresentation>(repr_);
    }

    RepresentationCache(const RepresentationCache& other) : repr(other.repr) {
        ON_DEBUG(printf("Hi, it's me - representation cache -> %p\n", this);
        printf("I'm copying him inside me -> %p\n", &other));
        for (const auto& [type, rep_] : other.cache) {
            ON_DEBUG(printf("Got type -> %d, cache -> %p\n", type, &cache);
            printf("Got other rep -> %p\n", rep_.get()));
            cache[type] = rep_->clone();
            ON_DEBUG(printf("Successfully cloned!\n"));
        }
    }

    RepresentationCache& operator=(const RepresentationCache& other) {
        if (this == &other) return *this;
        repr = other.repr;
        cache.clear();
        for (const auto& [type, rep_] : other.cache) {
            cache[type] = rep_->clone();
        }
        return *this;
    }

    RepresentationCache(RepresentationCache&&) noexcept = default;
    RepresentationCache& operator=(RepresentationCache&&) noexcept = default;

public: // getters && setters 
    const XYZVectorRepresentation& getXYZRepr() const {
        check_cache(RepresentationType::XYZ);
        return static_cast<XYZVectorRepresentation&>(*cache.at(RepresentationType::XYZ));
    }

    const PhiVectorRepresentation& getPhiRepr() const {
        check_cache(RepresentationType::Phi);
        return static_cast<PhiVectorRepresentation&>(*cache.at(RepresentationType::Phi));
    }

    RepresentationType getCurReprType() const {
        return repr;
    }

    float getX() const {
        auto repr = getXYZRepr();
        ON_DEBUG(printf("reprsentation pointer in getX = %p\n", &repr));
        return repr.getX();
    }

    float getY() const {
        auto repr = getXYZRepr();
        ON_DEBUG(printf("representation pointer in getY = %p\n", &repr));
        return repr.getY();
    }

    float getZ() const {
        auto repr = getXYZRepr();
        return repr.getZ();
    }

    float getPhi() const {
        auto repr = getPhiRepr();
        return repr.getPhi();        
    }

    float getTheta() const {
        auto repr = getPhiRepr();
        return repr.getTheta();        
    }

    float getLength() const {
        auto repr = getPhiRepr();
        return repr.getLength();        
    }

    void deleteAllExcept(RepresentationType keep) {
        for (auto it = cache.begin(); it != cache.end();) {
            if (it->first != keep) {
                ON_DEBUG(printf("IT->FIRST = %d", it->first));
                it = cache.erase(it);
            } else {
                ++it;
            }
        }
    }

    void setPhi(float newPhi) {
        get_mutable_phi_repr().setPhi(newPhi);
    }

    void setTheta(float newTheta) {
        get_mutable_phi_repr().setTheta(newTheta);
    } 

    void setLength(float newLength) {
        get_mutable_phi_repr().setLength(newLength);
    }

    void setX(float newX) {
        get_mutable_xyz_repr().setX(newX);        
    }

    void setY(float newY) {
        get_mutable_xyz_repr().setY(newY);
    }

    void setZ(float newZ) {
        get_mutable_xyz_repr().setZ(newZ);
    }
private:
    PhiVectorRepresentation& get_mutable_phi_repr() {
        check_cache(RepresentationType::Phi);
        repr = RepresentationType::Phi;
        deleteAllExcept(repr);
        return static_cast<PhiVectorRepresentation&>(*cache.at(RepresentationType::Phi));
    }

    XYZVectorRepresentation& get_mutable_xyz_repr() {
        ON_DEBUG(printf("gettint mutable representaion..."));
        check_cache(RepresentationType::XYZ);
        repr = RepresentationType::XYZ;
        deleteAllExcept(repr);
        return static_cast<XYZVectorRepresentation&>(*cache.at(RepresentationType::XYZ));
    }

    void check_cache(RepresentationType wanted) const {
        if (cache.find(wanted) != cache.end()) {
            ON_DEBUG(printf("FOUND IN CACHE - %d\n", wanted));
            return; 
        }

        switch (wanted) {
            case RepresentationType::XYZ: {
                assert(cache.count(RepresentationType::Phi) && "no phi to create xyz");
                ON_DEBUG(printf("CREATING XYZ REPRESENTATION!"));
                const auto& phiRep = static_cast<PhiVectorRepresentation&>(*cache.at(RepresentationType::Phi));
                cache[RepresentationType::XYZ] = std::make_unique<XYZVectorRepresentation>(toXYZ(phiRep));
                break;
            }
            case RepresentationType::Phi: {
                assert(cache.count(RepresentationType::XYZ) && "no xyz to create phi");
                ON_DEBUG(printf("CREATING PHI REPRESENTATION!\n"));
                const auto& xyzRep = static_cast<XYZVectorRepresentation&>(*cache.at(RepresentationType::XYZ));
                cache[RepresentationType::Phi] = std::make_unique<PhiVectorRepresentation>(toPhi(xyzRep));
                break;
            }
        }
    }

};


} 