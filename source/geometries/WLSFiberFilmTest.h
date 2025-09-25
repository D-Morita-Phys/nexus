// ----------------------------------------------------------------------------
// nexus | WLSFiberFilmTest.h
//
// KZen Chimney.
//
// KamLAND-Zen geometry of the chimney.
// ----------------------------------------------------------------------------

#ifndef WLSFIBER_FILM_TEST_H
#define WLSFIBER_FILM_TEST_H

#include "GeometryBase.h"

class G4Material;
class G4GenericMessenger;
namespace nexus { class SpherePointSampler; }


namespace nexus {

  /// Spherical chamber filled with xenon (liquid or gas)

  class WLSFiberFilmTest: public GeometryBase
  {
  public:
    /// Constructor
    WLSFiberFilmTest();
    /// Destructor
    ~WLSFiberFilmTest();

    /// Return vertex within region <region> of the chamber
    G4ThreeVector GenerateVertex(const G4String& /*region*/) const;

    void Construct();

  private:

    /// Messenger for the definition of control commands
    G4GenericMessenger* msg_;
  };

} // end namespace nexus

#endif
