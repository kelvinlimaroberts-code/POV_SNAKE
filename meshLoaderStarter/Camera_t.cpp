#include "Camera_t.h"



void Camera_t::Relocate(DirectX::SimpleMath::Vector3 newPos, DirectX::SimpleMath::Vector3 newTarget)
{
	if (debugMode)
	{
		position = DebugPosition;
		target = DebugTarget;
	}
	else
	{
		position = newPos;
		target = newTarget;
	}
}

void Camera_t::SetDebugMode(bool dbMode)
{
	debugMode = dbMode;
}

void Camera_t::ToggleDebugMode()
{
	debugMode = (!debugMode);
}

bool Camera_t::isInDebug()
{
	return debugMode;
}

DirectX::SimpleMath::Vector3& Camera_t::GetPositionRef()
{
	return position;
}

DirectX::SimpleMath::Vector3& Camera_t::GetTargetRef()
{
	return target;
}

const DirectX::SimpleMath::Vector3& Camera_t::GetCameraUp() const
{
	return CameraUp;
}

const float Camera_t::GetNearZ() const
{
	return NearZ;
}

const float Camera_t::GetFarZ() const
{
	return FarZ;
}



