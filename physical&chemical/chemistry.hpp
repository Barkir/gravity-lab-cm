#pragma once

#include <optional>
#include "particle.hpp"

namespace Chemistry {
class ChemistryEngine {

public:
    std::optional<ChemistryParticle> doReaction(ChemistryParticle& one, ChemistryParticle& two) {
        bool circleSquare = one.getParticleType() == ParticleType::PARTICLE_CIRCLE &&
                            two.getParticleType() == ParticleType::PARTICLE_SQUARE;
        bool squareCircle = one.getParticleType() == ParticleType::PARTICLE_SQUARE &&
                            two.getParticleType() == ParticleType::PARTICLE_CIRCLE;

        if (circleSquare || squareCircle) {
            return ChemistryParticle(ParticleType::PARTICLE_CIRCLE);
        }

        return std::nullopt;
    }

};

}
