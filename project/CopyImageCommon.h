#pragma once

#include "DirectXCommon.h"
#include "Matrix.h"
#include <array>
#include <wrl.h>

class CopyImageCommon {
public:
	enum class Effect {
		Copy,
		Grayscale,
		BoxFilter,
		GaussianFilter,
		LuminanceBasedOutline,
		DepthBasedOutline,
		Vignette,
		Count,
	};

	void Initialize(DirectXCommon* dxCommon);
	void SetProjectionInverse(const Matrix::Matrix4x4& projectionInverse);
	void SetEffect(Effect effect);
	void Draw(uint32_t srvIndex = 0);

	DirectXCommon* GetDxCommon() const { return dxCommon_; }

private:
	struct Material {
		Matrix::Matrix4x4 projectionInverse;
	};

	void CreateRootSignature();
	void CreateGraphicsPipelineState();

	DirectXCommon* dxCommon_ = nullptr;

	Microsoft::WRL::ComPtr<ID3D12Resource> materialResource = nullptr;
	Material* materialData = nullptr;
	Effect currentEffect_ = Effect::Copy;

	D3D12_ROOT_SIGNATURE_DESC descriptionRootSignature{};
	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature = nullptr;
	std::array<Microsoft::WRL::ComPtr<ID3D12PipelineState>, static_cast<size_t>(Effect::Count)> graphicsPipelineStates{};
	Microsoft::WRL::ComPtr<ID3DBlob> signatureBlob = nullptr;
	Microsoft::WRL::ComPtr<ID3DBlob> errorBlob = nullptr;
};
