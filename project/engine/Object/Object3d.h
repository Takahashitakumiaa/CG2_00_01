#pragma once
#include <Windows.h>
#include <wrl.h>
#include <d3d12.h>
#include "DirectXBasics.h"
#include "MyMath.h"
#include "TextureManager.h"
#include "WindowsApp.h"
#include "Model.h"
#include "ModelManager.h"

class Object3dBase;

//3Dオブジェクト
class Object3d
{
public:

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

	//setter
	void SetModel(Model* model) { this->model_ = model; }
	void SetModel(const std::string& filePath);

	void SetScale(const Vector3& scale) { this->transform.scale = scale; }
	void SetRotate(const Vector3& rotate) {
		this->transform.rotate = rotate;
	}
	void SetTranslate(const Vector3& translate) { this->transform.translate = translate; }
	void SetViewProjectionMatrix(const Matrix4x4& viewMatrix, const Matrix4x4& projectionMatrix) {
		this->viewMatrix_ = viewMatrix;
		this->projectionMatrix_ = projectionMatrix;
	}

	//getter
	const Vector3& GetScale()const { return transform.scale; }
	const Vector3& GetRotate() const { return transform.rotate; }
	const Vector3& GetTranslate()const { return transform.translate; }

private:

	Object3dBase* objectBase_ = nullptr;
	DirectXBasics* dxBasics_ = nullptr;
	Model* model_ = nullptr;

	//バッファリソース
	Microsoft::WRL::ComPtr <ID3D12Resource> transformationMatrixResource_;
	//バッファリソース内のデータを指すポインタ
	TransformationMatrix* transformationMatrixData = nullptr;

	//バッファリソース
	Microsoft::WRL::ComPtr <ID3D12Resource> directionalLightResource_;
	//バッファリソース内のデータを指すポインタ
	DirectionalLight* directionalLightData = nullptr;

	Transform transform{};
	Matrix4x4 viewMatrix_ = MakeIdentity4x4();
	Matrix4x4 projectionMatrix_ = MakeIdentity4x4();
};