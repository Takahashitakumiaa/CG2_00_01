#pragma once
#include <Windows.h>
#include <wrl.h>
#include <d3d12.h>
#include "DirectXBasics.h"
#include "MyMath.h"
#include "TextureManager.h"
#include "WindowsApp.h"

class Object3dBase;

//3Dオブジェクト
class Object3d
{
public:

	struct VertexData
	{
		Vector4 position;
		Vector2 texcoord;
		Vector3 normal;
	};

	struct MaterialData
	{
		std::string textureFilePath;
		uint32_t textureIndex = 0;
	};

	struct ModelData
	{
		std::vector<VertexData> vertices;
		MaterialData material;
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

	struct DirectionalLight
	{
		Vector4 color;//ライトの色
		Vector3 direction;//ライトの向き
		float intensity;//輝度
	};


	void Initialize(Object3dBase* objectBase);

	void Update();

	void Draw();

	//.mtlファイルの読み取り
	static MaterialData LoadMaterialTemplateFile(const std::string& directoryPath, const std::string& filename);

	//.objファイルの読み取り
	static ModelData LoadObjFile(const std::string& directoryPath, const std::string& filename);

private:

	Object3dBase* objectBase_ = nullptr;
	DirectXBasics* dxBasics_ = nullptr;

	ModelData modelData;

	Microsoft::WRL::ComPtr <ID3D12Resource> vertexResource_;
	//頂点リソースにデータを書き込む
	VertexData* vertexData = nullptr;
	//頂点バッファビューを生成する
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView;

	Microsoft::WRL::ComPtr <ID3D12Resource>materialResource_;
	//バッファリソース内のデータを指すポインタ
	Material* materialData = nullptr;

	//バッファリソース
	Microsoft::WRL::ComPtr <ID3D12Resource> transformationMatrixResource_;
	//バッファリソース内のデータを指すポインタ
	TransformationMatrix* transformationMatrixData = nullptr;

	//バッファリソース
	Microsoft::WRL::ComPtr <ID3D12Resource> directionalLightResource_;
	//バッファリソース内のデータを指すポインタ
	DirectionalLight* directionalLightData = nullptr;

	Transform transform;
	Transform cameraTransform;
};