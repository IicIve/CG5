#pragma once

#include "DirectXCommon.h"
#include <wrl.h>

class CopyImageCommon {
public:
	void Initialize(DirectXCommon* dxCommon);
	void Draw(uint32_t srvIndex = 0);

	DirectXCommon* GetDxCommon() const { return dxCommon_; }

private:
	void CreateRootSignature();
	void CreateGraphicsPipelineState();

	DirectXCommon* dxCommon_ = nullptr;

	D3D12_ROOT_SIGNATURE_DESC descriptionRootSignature{};
	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature = nullptr;
	Microsoft::WRL::ComPtr<ID3D12PipelineState> graphicsPipelineState = nullptr;
	Microsoft::WRL::ComPtr<ID3DBlob> signatureBlob = nullptr;
	Microsoft::WRL::ComPtr<ID3DBlob> errorBlob = nullptr;
};
