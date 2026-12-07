#pragma once
#include <Windows.h>
#include <wrl.h>
#include "DirectXBasics.h"

//3Dオブジェクト共通部
class Object3dBase
{
public:

	void Initialize(DirectXBasics* dxBasics);

	//共通描画設定
	void CommonDraw();

	//getter
	DirectXBasics* GetDxBasics()const { return dxBasics_; }

private:

	//RootSignature作成
	void RootSignatureCreation();

	//グラフィックスパイプラインの生成
	void GraphicsPipelineCreation();

	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature_;

	Microsoft::WRL::ComPtr <ID3D12PipelineState> graphicsPipelineState_;

	DirectXBasics* dxBasics_ = nullptr;
};