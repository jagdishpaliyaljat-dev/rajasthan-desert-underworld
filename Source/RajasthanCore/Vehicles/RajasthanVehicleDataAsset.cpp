// Copyright Epic Games, Inc. All Rights Reserved.

#include "Vehicles/RajasthanVehicleDataAsset.h"

URajasthanVehicleDataAsset::URajasthanVehicleDataAsset()
{
	auto AddDef = [this](FName ID, const TCHAR* Name, ERajasthanVehicleCategory Cat, const TCHAR* Sub, float TopSpeed, float Accel, float Mass, float Torque, float Fuel, float Mileage, int64 Price) {
		FRajasthanVehicleDefinition V;
		V.VehicleID = ID;
		V.DisplayName = FText::FromString(Name);
		V.Category = Cat;
		V.Subtitle = FText::FromString(Sub);
		V.Specs.MaxSpeedKmph = TopSpeed;
		V.Specs.Acceleration0To100 = Accel;
		V.Specs.MassKg = Mass;
		V.Specs.PeakTorqueNm = Torque;
		V.FuelCapacityLiters = Fuel;
		V.MileageKmPerLiter = Mileage;
		V.PriceRupees = Price;
		VehicleRoster.Add(V);
	};

	// CARS (7)
	AddDef(FName("Thar4x4"), TEXT("Mahindra Thar 4x4 Desert Edition"), ERajasthanVehicleCategory::SUV, TEXT("Rugged 4WD Dune Conqueror"), 165.0f, 8.2f, 1750.0f, 300.0f, 57.0f, 13.0f, 1600000);
	AddDef(FName("ScorpioN"), TEXT("Mahindra Scorpio N"), ERajasthanVehicleCategory::SUV, TEXT("Heavy Underworld Cartel SUV"), 180.0f, 7.8f, 2100.0f, 370.0f, 60.0f, 11.5f, 2200000);
	AddDef(FName("Fortuner"), TEXT("Toyota Fortuner VIP"), ERajasthanVehicleCategory::SUV, TEXT("Politician & Cartel Escort"), 190.0f, 7.2f, 2250.0f, 500.0f, 80.0f, 9.8f, 4200000);
	AddDef(FName("Bolero"), TEXT("Mahindra Bolero Camper"), ERajasthanVehicleCategory::SUV, TEXT("Indestructible Rural Workhorse"), 130.0f, 12.0f, 1650.0f, 215.0f, 60.0f, 14.5f, 980000);
	AddDef(FName("Swift"), TEXT("Maruti Swift Sport"), ERajasthanVehicleCategory::SedanHatchback, TEXT("Agile City Getaway Car"), 170.0f, 8.4f, 920.0f, 113.0f, 37.0f, 22.0f, 750000);
	AddDef(FName("Creta"), TEXT("Hyundai Creta SX"), ERajasthanVehicleCategory::SedanHatchback, TEXT("Modern Urban Crossover"), 185.0f, 8.0f, 1380.0f, 250.0f, 50.0f, 16.5f, 1500000);
	AddDef(FName("Nexon"), TEXT("Tata Nexon EV/Turbo"), ERajasthanVehicleCategory::SedanHatchback, TEXT("5-Star Safety Highway Runner"), 175.0f, 8.1f, 1420.0f, 260.0f, 44.0f, 17.0f, 1350000);

	// MOTORCYCLES (5)
	AddDef(FName("Bullet350"), TEXT("Royal Enfield Bullet 350"), ERajasthanVehicleCategory::Motorcycle, TEXT("Heavy Thumper Desert Cruiser"), 130.0f, 9.8f, 195.0f, 28.0f, 13.5f, 35.0f, 210000);
	AddDef(FName("Classic350"), TEXT("Royal Enfield Classic 350"), ERajasthanVehicleCategory::Motorcycle, TEXT("Heritage Highway Roadster"), 135.0f, 9.4f, 195.0f, 27.0f, 13.0f, 36.0f, 225000);
	AddDef(FName("Duke390"), TEXT("KTM Duke 390"), ERajasthanVehicleCategory::Motorcycle, TEXT("Corner Rocket Streetfighter"), 170.0f, 5.2f, 168.0f, 37.0f, 13.4f, 26.0f, 310000);
	AddDef(FName("Pulsar220"), TEXT("Bajaj Pulsar 220F"), ERajasthanVehicleCategory::Motorcycle, TEXT("Semi-Faired Fast Commuter"), 145.0f, 7.8f, 160.0f, 18.5f, 15.0f, 38.0f, 140000);
	AddDef(FName("Splendor"), TEXT("Hero Splendor Plus"), ERajasthanVehicleCategory::Motorcycle, TEXT("Unbreakable Desert Commuter"), 95.0f, 14.5f, 112.0f, 8.0f, 9.8f, 65.0f, 78000);

	// COMMERCIAL & UTILITY (7)
	AddDef(FName("AutoRickshaw"), TEXT("Bajaj Compact Auto-Rickshaw"), ERajasthanVehicleCategory::Commercial, TEXT("Three-Wheeled Narrow Alley Taxi"), 65.0f, 16.0f, 350.0f, 19.0f, 8.0f, 28.0f, 240000);
	AddDef(FName("Tractor"), TEXT("Mahindra 575 DI Farm Tractor"), ERajasthanVehicleCategory::Commercial, TEXT("Heavy High-Torque Agricultural Diesel"), 40.0f, 18.0f, 2100.0f, 178.0f, 48.0f, 8.5f, 680000);
	AddDef(FName("CityBus"), TEXT("Tata Marcopolo City Bus"), ERajasthanVehicleCategory::Commercial, TEXT("Mass Transit Municipal Carrier"), 90.0f, 22.0f, 8500.0f, 650.0f, 160.0f, 4.2f, 3200000);
	AddDef(FName("HighwayTruck"), TEXT("Tata Prima 10-Wheeler Truck"), ERajasthanVehicleCategory::Commercial, TEXT("Heavy Interstate Cargo Hauler"), 110.0f, 20.0f, 12000.0f, 1100.0f, 350.0f, 3.8f, 4800000);
	AddDef(FName("CamperPickup"), TEXT("Mahindra Bolero Maxi Truck"), ERajasthanVehicleCategory::Commercial, TEXT("Open Bed Contraband Transporter"), 120.0f, 13.5f, 1850.0f, 195.0f, 55.0f, 13.0f, 820000);
	AddDef(FName("PoliceSUV"), TEXT("Rajasthan Police Interceptor"), ERajasthanVehicleCategory::Emergency, TEXT("Armored State Pursuit Vehicle"), 185.0f, 7.5f, 2150.0f, 380.0f, 65.0f, 11.0f, 2500000);
	AddDef(FName("Ambulance"), TEXT("Force Traveller Ambulance"), ERajasthanVehicleCategory::Emergency, TEXT("Life Support Emergency Van"), 135.0f, 14.0f, 3100.0f, 240.0f, 70.0f, 10.0f, 1850000);
}

bool URajasthanVehicleDataAsset::FindVehicleByID(FName ID, FRajasthanVehicleDefinition& OutDef) const
{
	for (const auto& Def : VehicleRoster)
	{
		if (Def.VehicleID == ID)
		{
			OutDef = Def;
			return true;
		}
	}
	return false;
}
