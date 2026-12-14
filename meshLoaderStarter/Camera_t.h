#pragma once
#include "D3DUtil.h"
class Camera_t
{
public:
	void Relocate(DirectX::SimpleMath::Vector3 newPos = DebugPosition, DirectX::SimpleMath::Vector3 newTarget = DebugTarget);
	void SetDebugMode(bool dbMode = true);
	void ToggleDebugMode();
	bool isInDebug();
	DirectX::SimpleMath::Vector3& GetPositionRef();
	DirectX::SimpleMath::Vector3& GetTargetRef();
	const DirectX::SimpleMath::Vector3& GetCameraUp() const;
	const float GetNearZ() const;
	const float GetFarZ() const;
private:
	static constexpr float NearZ = 1.f;
	static constexpr float FarZ = 1000.f;
	static constexpr DirectX::SimpleMath::Vector3 DebugPosition = DirectX::SimpleMath::Vector3(2, 38, 0);
	static constexpr DirectX::SimpleMath::Vector3 DebugTarget = DirectX::SimpleMath::Vector3(0, 0, 0);
	static constexpr DirectX::SimpleMath::Vector3 CameraUp = DirectX::SimpleMath::Vector3(0, 1, 0);
	DirectX::SimpleMath::Vector3 position = DebugPosition;
	DirectX::SimpleMath::Vector3 target = DebugTarget;
	bool debugMode = false;
	
};

