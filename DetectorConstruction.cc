//DetctorConstruction.cc...Pyramid
#include "DetectorConstruction.hh"

#include "G4Box.hh"
#include "G4Trd.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"

namespace B1
{

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    // 1. Material
    auto nist = G4NistManager::Instance();

    auto air = nist->FindOrBuildMaterial("G4_AIR");

    auto Ca = nist->FindOrBuildElement("Ca");
    auto C  = nist->FindOrBuildElement("C");
    auto O  = nist->FindOrBuildElement("O");

    auto limestone = new G4Material(
        "Limestone",
        2.3*g/cm3,
        3
    );

    limestone->AddElement(Ca, 1);
    limestone->AddElement(C,  1);
    limestone->AddElement(O,  3);


    // 2. World
    auto solidWorld = new G4Box(
        "World",
        250*m,
        250*m,
        250*m
    );

    auto logicWorld = new G4LogicalVolume(
        solidWorld,
        air,
        "World"
    );

    auto physWorld = new G4PVPlacement(
        nullptr,
        G4ThreeVector(),
        logicWorld,
        "World",
        nullptr,
        false,
        0,
        true
    );


    // 3. Pyramid
    G4double base   = 230*m;
    G4double height = 146*m;
    G4double top    = 2*cm;

    auto solidPyramid = new G4Trd(
        "Pyramid",
        base/2,
        top/2,
        base/2,
        top/2,
        height/2
    );

    auto logicPyramid = new G4LogicalVolume(
        solidPyramid,
        limestone,
        "Pyramid"
    );

    new G4PVPlacement(
        nullptr,
        G4ThreeVector(0, 0, height/2),
        logicPyramid,
        "Pyramid",
        logicWorld,
        false,
        0,
        true
    );


    // 4. Visualization
    logicWorld->SetVisAttributes(
        G4VisAttributes::GetInvisible()
    );

    auto pyramidVis = new G4VisAttributes(
        G4Colour(0.85, 0.70, 0.45)
    );

    pyramidVis->SetVisibility(true);
    pyramidVis->SetForceSolid(true);

    logicPyramid->SetVisAttributes(pyramidVis);


    // 5. Scoring volume
    fScoringVolume = logicPyramid;

    return physWorld;
}

}
