#pragma once
#include <Windows.h>
#include <wrl.h>
#include <d3d12.h>
#include <string>
#include <vector>
#include "DirectXBasics.h"
#include "externals/DirectXTex/DirectXTex.h"

class TextureManager
{
private:

	//テクスチャ１枚分のデータ
	struct TextureData
	{
		std::string filePath;
		DirectX::TexMetadata metadata;
		Microsoft::WRL::ComPtr<ID3D12Resource> resource;
		Microsoft::WRL::ComPtr<ID3D12Resource> intermediateResource;
		D3D12_CPU_DESCRIPTOR_HANDLE srvHandleCPU;
		D3D12_GPU_DESCRIPTOR_HANDLE srvHandleGPU;
	};

	static TextureManager* instance;

	//SRVインデックスの開始番号
	static uint32_t kSRVIndexTop;

	TextureManager() = default;
	~TextureManager() = default;
	TextureManager(TextureManager&) = default;
	TextureManager& operator=(TextureManager&) = default;

	DirectXBasics* dxBasics_ = nullptr;

	//テクスチャデータ
	std::vector<TextureData> textureDatas;
public:
	//シングルトンインスタンスの取得
	static TextureManager* GetInstance();
	//終了
	void Finalize();
	//初期化
	void Initialize(DirectXBasics* dxBasics);

	//テクスチャファイルの読み込み
	void LoadTexture(const std::string& filePath);

	// 中間リソースをまとめて解放
	void ReleaseIntermediateResources();

	//SRVインデックスの開始番号
	uint32_t GetTextureIndexByFilePath(const std::string& filePath);
	//テクスチャ番号からGPUハンドルを取得
	D3D12_GPU_DESCRIPTOR_HANDLE GetSrvHandleGPU(uint32_t textureIndex);

	//メタデータを取得
	const DirectX::TexMetadata& GetMetaData(uint32_t textureIndex);
};