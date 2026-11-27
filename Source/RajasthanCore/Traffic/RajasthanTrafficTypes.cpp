// Copyright Epic Games, Inc. All Rights Reserved.

#include "Traffic/RajasthanTrafficTypes.h"

FRajasthanTrafficVehicleConfig FRajasthanTrafficVehicleConfig::GetDefaultConfigForType(ERajasthanTrafficVehicleType InType)
{
	FRajasthanTrafficVehicleConfig Cfg;
	Cfg.VehicleType = InType;

	switch (InType)
	{
	case ERajasthanTrafficVehicleType::Car:
		Cfg.MaxSpeedKmph = 65.0f;
		Cfg.NormalAcceleration = 3.5f;
		Cfg.NormalBraking = 4.8f;
		Cfg.EmergencyBraking = 8.5f;
		Cfg.MaxSteeringAngle = 36.0f;
		Cfg.VehicleLength = 430.0f;
		Cfg.VehicleWidth = 175.0f;
		Cfg.SafeHeadwayTimeSec = 1.8f;
		Cfg.MinimumStandstillDistance = 350.0f;
		Cfg.bIsEmergencyVehicle = false;
		Cfg.EngineAudioPitchBase = 1.0f;
		Cfg.HornPitch = 1.0f;
		break;

	case ERajasthanTrafficVehicleType::SUV:
		Cfg.MaxSpeedKmph = 75.0f;
		Cfg.NormalAcceleration = 3.8f;
		Cfg.NormalBraking = 4.5f;
		Cfg.EmergencyBraking = 8.0f;
		Cfg.MaxSteeringAngle = 34.0f;
		Cfg.VehicleLength = 480.0f;
		Cfg.VehicleWidth = 190.0f;
		Cfg.SafeHeadwayTimeSec = 2.0f;
		Cfg.MinimumStandstillDistance = 400.0f;
		Cfg.bIsEmergencyVehicle = false;
		Cfg.EngineAudioPitchBase = 0.85f;
		Cfg.HornPitch = 0.9f;
		break;

	case ERajasthanTrafficVehicleType::Motorcycle:
		Cfg.MaxSpeedKmph = 70.0f;
		Cfg.NormalAcceleration = 4.8f;
		Cfg.NormalBraking = 5.5f;
		Cfg.EmergencyBraking = 9.0f;
		Cfg.MaxSteeringAngle = 42.0f;
		Cfg.VehicleLength = 220.0f;
		Cfg.VehicleWidth = 85.0f;
		Cfg.SafeHeadwayTimeSec = 1.4f;
		Cfg.MinimumStandstillDistance = 250.0f;
		Cfg.bIsEmergencyVehicle = false;
		Cfg.EngineAudioPitchBase = 1.35f;
		Cfg.HornPitch = 1.25f;
		break;

	case ERajasthanTrafficVehicleType::Scooter:
		Cfg.MaxSpeedKmph = 50.0f;
		Cfg.NormalAcceleration = 3.0f;
		Cfg.NormalBraking = 4.5f;
		Cfg.EmergencyBraking = 7.5f;
		Cfg.MaxSteeringAngle = 45.0f;
		Cfg.VehicleLength = 190.0f;
		Cfg.VehicleWidth = 75.0f;
		Cfg.SafeHeadwayTimeSec = 1.3f;
		Cfg.MinimumStandstillDistance = 220.0f;
		Cfg.bIsEmergencyVehicle = false;
		Cfg.EngineAudioPitchBase = 1.45f;
		Cfg.HornPitch = 1.4f;
		break;

	case ERajasthanTrafficVehicleType::AutoRickshaw:
		Cfg.MaxSpeedKmph = 45.0f;
		Cfg.NormalAcceleration = 2.6f;
		Cfg.NormalBraking = 4.0f;
		Cfg.EmergencyBraking = 7.0f;
		Cfg.MaxSteeringAngle = 48.0f;
		Cfg.VehicleLength = 280.0f;
		Cfg.VehicleWidth = 135.0f;
		Cfg.SafeHeadwayTimeSec = 1.5f;
		Cfg.MinimumStandstillDistance = 280.0f;
		Cfg.bIsEmergencyVehicle = false;
		Cfg.EngineAudioPitchBase = 1.2f;
		Cfg.HornPitch = 1.15f;
		break;

	case ERajasthanTrafficVehicleType::Bus:
		Cfg.MaxSpeedKmph = 55.0f;
		Cfg.NormalAcceleration = 1.8f;
		Cfg.NormalBraking = 3.2f;
		Cfg.EmergencyBraking = 6.0f;
		Cfg.MaxSteeringAngle = 28.0f;
		Cfg.VehicleLength = 1150.0f;
		Cfg.VehicleWidth = 255.0f;
		Cfg.SafeHeadwayTimeSec = 2.8f;
		Cfg.MinimumStandstillDistance = 600.0f;
		Cfg.bIsEmergencyVehicle = false;
		Cfg.EngineAudioPitchBase = 0.65f;
		Cfg.HornPitch = 0.65f;
		break;

	case ERajasthanTrafficVehicleType::Truck:
		Cfg.MaxSpeedKmph = 50.0f;
		Cfg.NormalAcceleration = 1.6f;
		Cfg.NormalBraking = 3.0f;
		Cfg.EmergencyBraking = 5.8f;
		Cfg.MaxSteeringAngle = 26.0f;
		Cfg.VehicleLength = 980.0f;
		Cfg.VehicleWidth = 250.0f;
		Cfg.SafeHeadwayTimeSec = 3.0f;
		Cfg.MinimumStandstillDistance = 650.0f;
		Cfg.bIsEmergencyVehicle = false;
		Cfg.EngineAudioPitchBase = 0.6f;
		Cfg.HornPitch = 0.6f;
		break;

	case ERajasthanTrafficVehicleType::Tractor:
		Cfg.MaxSpeedKmph = 32.0f;
		Cfg.NormalAcceleration = 1.4f;
		Cfg.NormalBraking = 2.8f;
		Cfg.EmergencyBraking = 5.0f;
		Cfg.MaxSteeringAngle = 30.0f;
		Cfg.VehicleLength = 650.0f;
		Cfg.VehicleWidth = 210.0f;
		Cfg.SafeHeadwayTimeSec = 2.5f;
		Cfg.MinimumStandstillDistance = 500.0f;
		Cfg.bIsEmergencyVehicle = false;
		Cfg.EngineAudioPitchBase = 0.7f;
		Cfg.HornPitch = 0.75f;
		break;

	case ERajasthanTrafficVehicleType::PoliceVehicle:
		Cfg.MaxSpeedKmph = 90.0f;
		Cfg.NormalAcceleration = 4.5f;
		Cfg.NormalBraking = 5.2f;
		Cfg.EmergencyBraking = 9.5f;
		Cfg.MaxSteeringAngle = 36.0f;
		Cfg.VehicleLength = 480.0f;
		Cfg.VehicleWidth = 190.0f;
		Cfg.SafeHeadwayTimeSec = 1.5f;
		Cfg.MinimumStandstillDistance = 350.0f;
		Cfg.bIsEmergencyVehicle = true;
		Cfg.EngineAudioPitchBase = 0.95f;
		Cfg.HornPitch = 1.1f;
		break;

	case ERajasthanTrafficVehicleType::Ambulance:
		Cfg.MaxSpeedKmph = 85.0f;
		Cfg.NormalAcceleration = 3.8f;
		Cfg.NormalBraking = 4.8f;
		Cfg.EmergencyBraking = 8.8f;
		Cfg.MaxSteeringAngle = 32.0f;
		Cfg.VehicleLength = 550.0f;
		Cfg.VehicleWidth = 205.0f;
		Cfg.SafeHeadwayTimeSec = 1.6f;
		Cfg.MinimumStandstillDistance = 380.0f;
		Cfg.bIsEmergencyVehicle = true;
		Cfg.EngineAudioPitchBase = 0.85f;
		Cfg.HornPitch = 1.05f;
		break;
	}

	return Cfg;
}
