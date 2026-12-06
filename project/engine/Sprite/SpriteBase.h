#pragma once
#include <Windows.h>
#include <wrl.h>
#include "DirectXBasics.h"

class SpriteBase
{
public:

	void Initialize(DirectXBasics* dxBasics);

	//共通描画設定
	void CommonDraw();

	DirectXBasics* GetDirectXBasics()const { return dxBasics_; }

	/*ID3D12Resource* GetTextureBuffer(uint32_t index)const { return textureBuffers_[index].Get(); }*/

private:

	//RootSignature作成
	void RootSignatureCreation();

	//グラフィックスパイプラインの生成
	void GraphicsPipelineCreation();

	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature_;

	Microsoft::WRL::ComPtr <ID3D12PipelineState> graphicsPipelineState_;

	DirectXBasics* dxBasics_ = nullptr;
};