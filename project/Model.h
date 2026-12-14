#pragma once
#include <Windows.h>
#include <wrl.h>
#include "DirectXBasics.h"
#include "ModelBase.h"
#include "MyMath.h"
#include "TextureManager.h"

class Model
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

	void Initialize(ModelBase* modelBase, const std::string& directorypath, const std::string& filename);

	void Draw();

	//.mtlファイルの読み取り
	static MaterialData LoadMaterialTemplateFile(const std::string& directoryPath, const std::string& filename);

	//.objファイルの読み取り
	static ModelData LoadObjFile(const std::string& directoryPath, const std::string& filename);

private:

	//ModelBaseのポインタ
	ModelBase* modelBase = nullptr;
	DirectXBasics* dxBasics_ = nullptr;

	//OBJファイルのデータ
	ModelData modelData;

	Microsoft::WRL::ComPtr <ID3D12Resource> vertexResource_;
	//頂点リソースにデータを書き込む
	VertexData* vertexData = nullptr;
	//頂点バッファビューを生成する
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};

	Microsoft::WRL::ComPtr <ID3D12Resource>materialResource_;
	//バッファリソース内のデータを指すポインタ
	Material* materialData = nullptr;
};