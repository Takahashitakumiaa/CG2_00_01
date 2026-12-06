#pragma once
#include <Windows.h>
#include <wrl.h>
#include <d3d12.h>
#include "SpriteBase.h"
#include "DirectXBasics.h"
#include "MyMath.h"
#include "TextureManager.h"

class SpriteBase;

class Sprite
{
public:

	struct VertexData
	{
		Vector4 position;
		Vector2 texcoord;
		Vector3 normal;
	};

	struct Material
	{
		Vector4 color;
		int32_t enableLighing;
		float padding[3];
		Matrix4x4 uvTransform;
	};

	struct TransformationMatrix
	{
		Matrix4x4 WVP;
		Matrix4x4 World;
	};

	void Initialize(SpriteBase* spriteBase, std::string textureFilePath, D3D12_GPU_VIRTUAL_ADDRESS lightBufferAddress);

	void Update();

	void Draw();

	//getter
	const Vector2& GetPosition() const { return position; }
	float GetRotation() const { return rotation; }
	const Vector4& GetColor()const { return materialData->color; }
	const Vector2& GetSize()const { return size; }
	const Vector2& GetAnchorPoint()const { return anchorPoint; }
	const bool GetFlipX()const { return isFlipX_; }
	const bool GetFlipY()const { return isFlipY_; }

	const Vector2& GetTextureLeftTop()const { return textureLeftTop; }
	const Vector2& GetTextureSize()const { return textureSize; }

	//setter
	void SetPosition(const Vector2& position) { this->position = position; }
	void SetRotation(float rotation) { this->rotation = rotation; }
	void SetColor(const Vector4& color) { materialData->color = color; }
	void SetSize(const Vector2& size) { this->size = size; }

	void SetTexture(const std::string& textureFilePath);

	void SetAnchorPoint(const Vector2& anchorPoint) { this->anchorPoint = anchorPoint; }
	void SetFlipX(bool isFlipX) { this->isFlipX_ = isFlipX; }
	void SetFlipY(bool isFlipY) { this->isFlipY_ = isFlipY; }

	void SetTextureLeftTop(const Vector2& textureLeftTop) { this->textureLeftTop = textureLeftTop; }
	void SetTextureSize(const Vector2& textureSize) { this->textureSize = textureSize; }

private:

	//テクスチャサイズをイメージに合わせる
	void AdjustTextureSize();

	SpriteBase* spriteBase_ = nullptr;
	DirectXBasics* dxBasics_ = nullptr;

	//バッファリソース
	Microsoft::WRL::ComPtr <ID3D12Resource> vertexResource_;
	Microsoft::WRL::ComPtr <ID3D12Resource> indexResource_; 
	Microsoft::WRL::ComPtr <ID3D12Resource> materialResource_;
	Microsoft::WRL::ComPtr <ID3D12Resource> transformationMatrixResource_;

	//頂点リソースにデータを書き込む
	VertexData* vertexData = nullptr;
	//インデックスリソースにデータを書き込む
	uint32_t* indexData = nullptr;
	//バッファリソース内のデータを指すポイント
	Material* materialData = nullptr;
	//データを書き込む
	TransformationMatrix* transformationMatrixData = nullptr;

	//頂点バッファビューを生成する
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView;
	D3D12_INDEX_BUFFER_VIEW indexBufferView;

	D3D12_GPU_VIRTUAL_ADDRESS lightBufferAddress_ = 0;

	Vector2 position = { 0.0f,0.0f };

	float rotation = 0.0f;
	Vector2 size = { 640.0f,360.0f };

	//テクスチャ番号
	uint32_t textureIndex = 0;

	Vector2 anchorPoint = { 0.0f,0.0f };

	//左右フリップ
	bool isFlipX_ = false;
	//上下フリップ
	bool isFlipY_ = false;

	//テクスチャ左上座標
	Vector2 textureLeftTop = { 0.0f,0.0f };
	//テクスチャ切り出しサイズ
	Vector2 textureSize = { 100.0f,100.0f };

	////テクスチャ左上座標
	//DirectX::XMFLOAT2 textureLeftTop_ = { 0.0,0.0f };
	////テクスチャ切り出しサイズ
	//DirectX::XMFLOAT2 textureSize_ = { 100.0f,100.0f };
};