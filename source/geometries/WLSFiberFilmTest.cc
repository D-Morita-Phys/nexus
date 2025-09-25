// ----------------------------------------------------------------------------
// nexus | WLSFiberFilmTest.cc
//
// KamLAND-Zen chimney
//
// ----------------------------------------------------------------------------

#include "WLSFiberFilmTest.h"

#include "SpherePointSampler.h"
#include "MaterialsList.h"
#include "IonizationSD.h"
#include "FactoryBase.h"
#include "Visibilities.h"
#include "GenericWLSFiber.h"
#include "OpticalMaterialProperties.h"
#include "GenericPhotosensor.h"

#include <G4GenericMessenger.hh>
#include <G4Tubs.hh>
#include <G4Box.hh>
#include <G4NistManager.hh>
#include <G4LogicalVolume.hh>
#include <G4PVPlacement.hh>
#include <G4Material.hh>
#include <G4VisAttributes.hh>
#include <G4SDManager.hh>
#include <G4VUserDetectorConstruction.hh>
#include <G4OpticalSurface.hh>
#include <G4LogicalSkinSurface.hh>
#include <G4SubtractionSolid.hh>

#include <CLHEP/Units/SystemOfUnits.h>

using namespace nexus;
using namespace CLHEP;

REGISTER_CLASS(WLSFiberFilmTest, GeometryBase)

namespace nexus
{

  WLSFiberFilmTest::WLSFiberFilmTest() : GeometryBase()
  {
    msg_ = new G4GenericMessenger(this, "/Geometry/WLSFiberFilmTest/",
                                  "Control commands of geometry WLSFiberFilmTest.");
  }

  WLSFiberFilmTest::~WLSFiberFilmTest()
  {
    delete msg_;
  }

  void WLSFiberFilmTest::Construct()
  {
    G4String name = "WLSFIBER_FILM_TEST";

    // Define 'World Volume'
    // Define the shape of solid
    G4double leng_X_World = 10.0*cm;           // X-full-length of world
    G4double leng_Y_World = 10.0*cm;           // Y-full-length of world
    G4double leng_Z_World = 20.0*cm;           // Z-full-length of world
    auto lab = new G4Box{ "LAB", leng_X_World/2.0, leng_Y_World/2.0, leng_Z_World/2.0 };

    // Define the logical volume
    G4Material* materi_World = G4NistManager::Instance()->FindOrBuildMaterial( "G4_AIR" );
    auto logVol_World = new G4LogicalVolume{ lab, materi_World, "LogVol_World" };
    logVol_World->SetVisAttributes ( G4VisAttributes::GetInvisible() );

    GeometryBase::SetLogicalVolume( logVol_World );

    // Placement of 'World Volume'
    G4int copyNum_World = 0;                 // Set ID number of world
    auto physVol_World  = new G4PVPlacement{ G4Transform3D(), "PhysVol_World",
                                           logVol_World, 0, false, copyNum_World };



    // Define 'WLS Fiber detector'
    // Define the WLS fiber
    G4double fiber_length = 70 * mm;
    G4double fiber_diameter = 1 * mm;
    GenericWLSFiber *fiber_ = new GenericWLSFiber(
      "B2",  // name
      true,  // verbosity
      true,  // isround
      fiber_diameter,  // thickness
      fiber_length,  // length
      true,  // double clad
      false, // with_coating,
      true, // alminized end
      materials::PS(), // core material
      nullptr,  // coatilng materials
      true  // visibility
      );
    fiber_->SetCoreOpticalProperties(opticalprops::B2());
    fiber_->Construct();

    G4LogicalVolume *fiber_logic = fiber_->GetLogicalVolume();
    fiber_logic->SetVisAttributes(BlueAlpha());


    // Define the supporter with a ditch
    G4double supporter_x = 20 * mm;
    G4double supporter_y = 70 * mm;
    G4double supporter_z = 5 * mm;

    G4double ditch_x = 6 * mm;
    G4double ditch_y = 70 * mm;
    G4double ditch_z = 1 * mm;

    /// make geometry
    G4Box* supporter_box = new G4Box("Supporter", supporter_x / 2, supporter_y / 2, supporter_z / 2);
    G4Box* ditch_box = new G4Box("Ditch", ditch_x / 2, ditch_y / 2, ditch_z / 2);
    G4ThreeVector ditch_position(0, 0, (supporter_z - ditch_z) / 2);
    G4SubtractionSolid* supporter_with_ditch = new G4SubtractionSolid("SupporterWithDitch", supporter_box, ditch_box, nullptr, ditch_position);

    /// declare material and logical volume
    G4Material *ptfe_material = G4NistManager::Instance()->FindOrBuildMaterial("G4_TEFLON");
    ptfe_material->SetMaterialPropertiesTable(opticalprops::PTFE());
    G4LogicalVolume* supporter_logic = new G4LogicalVolume(supporter_with_ditch, ptfe_material, "SupporterWithDitch");
    supporter_logic->SetVisAttributes(White());
    //supporter_logic->SetVisAttributes(G4VisAttributes::GetInvisible());


    // Define rid for supporter
    G4double rid_x = 20 * mm;
    G4double rid_y = 70 * mm;
    G4double rid_z = 1 * mm;

    G4double window_x = 6 * mm;
    G4double window_y = 6 * mm;
    G4double window_z = 1 * mm;

    //G4double window_center_y = 20 * mm;
    G4double window_center_y = 0 * mm;

    /// make geometry
    G4Box* rid_box = new G4Box("Rid", rid_x / 2, rid_y/ 2, rid_z / 2);
    G4Box* window_box = new G4Box("window", window_x / 2, window_y / 2, window_z / 2);
    G4ThreeVector window_position(0, window_center_y, 0);
    G4SubtractionSolid* supporter_with_rid = new G4SubtractionSolid("SupporterWithWindow", rid_box, window_box, nullptr, window_position);
    G4LogicalVolume* rid_logic = new G4LogicalVolume(supporter_with_rid, ptfe_material, "SupporterWithWindow");
    rid_logic->SetVisAttributes(BlueAlpha());
    //rid_logic->SetVisAttributes(G4VisAttributes::GetInvisible());

    // Define SiPM
    GenericPhotosensor *photosensor = new GenericPhotosensor("SIPM_FIBER", ditch_x, fiber_diameter, 1 * mm);
    const G4int entries = 9;
    G4double eff_energies[entries] =
        {
            h_Planck * c_light / (900.59 * nm), h_Planck * c_light / (732.07 * nm),
            h_Planck * c_light / (598.58 * nm), h_Planck * c_light / (501.07 * nm),
            h_Planck * c_light / (457.51 * nm), h_Planck * c_light / (419.64 * nm),
            h_Planck * c_light / (371.36 * nm), h_Planck * c_light / (339.17 * nm),
            h_Planck * c_light / (319.29 * nm)};
    G4double eff[entries] =
        {
            0.04, 0.15,
            0.33, 0.48,
            0.50, 0.47,
            0.34, 0.17,
            0.03};
    G4MaterialPropertiesTable *photosensor_mpt = new G4MaterialPropertiesTable();
    photosensor_mpt->AddProperty("EFFICIENCY", eff_energies, eff, entries);
    photosensor->SetVisibility(true);
    photosensor->SetWindowRefractiveIndex(opticalprops::OptCoupler()->GetProperty("RINDEX"));
    photosensor->SetOpticalProperties(photosensor_mpt);
    photosensor->SetSensorDepth(1);
    photosensor->Construct();
    G4LogicalVolume *photosensor_logic = photosensor->GetLogicalVolume();



    // Placement of 'WLS Fiber Detector' into 'World Volume'
    // Create G4Transform3D to define rotation/translation
    /// fibers
    G4int n_fibers = 6;
    for (G4int i = 0; i < n_fibers; i++) {
      G4RotationMatrix *rot_fiber = new G4RotationMatrix();
      rot_fiber->rotateX(90 * deg);
      G4double x_pos = ((i * fiber_diameter) - (fiber_diameter * (n_fibers/2.0)) + (fiber_diameter/2.0)) * mm;
      new G4PVPlacement(rot_fiber,
                        G4ThreeVector(x_pos, 0, (supporter_z - ditch_z)/2),
                        fiber_logic,
                        "FIBER",
                        logVol_World,
                        true,
                        0,
                        true);
    }
    /// supporter
    G4RotationMatrix *rot_supporter = new G4RotationMatrix();
    rot_supporter->rotateX(0 * deg);
    new G4PVPlacement(rot_supporter,
                      G4ThreeVector(0,0,0),
                      supporter_logic,
                      "SUPPORTER",
                      logVol_World,
                      false,
                      0,
                      true);
    /// rid
    G4RotationMatrix *rot_rid = new G4RotationMatrix();
    rot_rid->rotateX(0 * deg);
    new G4PVPlacement(rot_rid,
                      G4ThreeVector(0,0,(supporter_z + rid_z)/2),
                      rid_logic,
                      "RID",
                      logVol_World,
                      false,
                      0,
                      true);
    /// photosensor
    G4RotationMatrix *photosensor_rot = new G4RotationMatrix();
    photosensor_rot->rotateX(90 * deg);
    new G4PVPlacement(photosensor_rot,
                      G4ThreeVector(0,fiber_length/2 + 0.5,(supporter_z - ditch_z)/2),
                      photosensor_logic,
                      "FIBERSENSOR",
                      logVol_World,
                      true,
                      0,
                      true);
  }

  G4ThreeVector WLSFiberFilmTest::GenerateVertex(const G4String & /*region*/) const
  {
    return G4ThreeVector(0., 1. * mm, 1 * cm);
  }

} // end namespace nexus
