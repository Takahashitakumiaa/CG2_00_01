#include "Object3d.h"
#include "Object3dBase.h"
#include <fstream>
#include <sstream>
#include <cassert>

using namespace Microsoft::WRL;

void Object3d::Initialize(Object3dBase* objectBase)
{
	//引数で受け取ってメンバ変数に記録する
	this->objectBase_ = objectBase;
	dxBasics_ = objectBase_->GetDxBasics();

	transformationMatrixResource_ = dxBasics_->CreateBufferResource(sizeof(TransformationMatrix));
	//書き込むためのアドレスを取得
	transformationMatrixResource_->Map(0, nullptr, reinterpret_cast<void**>(&transformationMatrixData));

	//単位行列を書き込んでおく
	transformationMatrixData->WVP = MakeIdentity4x4();
	transformationMatrixData->World = MakeIdentity4x4();

	directionalLightResource_ = dxBasics_->CreateBufferResource(sizeof(DirectionalLight));
	directionalLightResource_->Map(0, nullptr, reinterpret_cast<void**>(&directionalLightData));

	directionalLightData->color = Vector4(1.0f, 1.0f, 1.0f, 1.0f);        // 白い光
	Vector3 lightDirObj = { 1.0f, -1.0f, 1.0f }; // 斜め下を向く光の例
	directionalLightData->direction = Normalize(lightDirObj);  // 真上から真下へ照らす
	directionalLightData->intensity = 1.0f;                               // 輝度1.0

	transform = { {1.0f,1.0f,1.0f},{0.0f,0.0f,0.0f} ,{0.0f,0.0f,0.0f} };

	cameraTransform = {
			{1.0f,1.0f,1.0f},
			{std::numbers::pi_v<float> / 3.0f,std::numbers::pi_v<float>,0.0f},
			{0.0f,23.0f,10.0f}
	};
}

void Object3d::Update()
{
	Matrix4x4 worldMatrix = MakeAffineMatrix(transform.scale, transform.rotate, transform.translate);

	Matrix4x4 cameraMatrix = MakeAffineMatrix(cameraTransform.scale, cameraTransform.rotate, cameraTransform.translate);

	Matrix4x4 viewMatrix= Inverse(cameraMatrix);
	Matrix4x4 projectionMatrix = MakePerspectiveFovMatrix(
		0.45f, float(WindowsApp::kClientWidth) / float(WindowsApp::kClientHeight), 0.1f, 100.0f
	);

	transformationMatrixData->WVP = Multiply(worldMatrix, Multiply(viewMatrix, projectionMatrix));
	transformationMatrixData->World = worldMatrix;
}

void Object3d::Draw()
{
	ID3D12GraphicsCommandList* commandList = dxBasics_->GetCommandList();

	// 座標変換行列CBufferの場所を設定 (rootParameter[1] -> b0 VS)
	commandList->SetGraphicsRootConstantBufferView(1, transformationMatrixResource_->GetGPUVirtualAddress());

	// 平行光源CBufferの場所を設定 (rootParameter[3] -> b1 PS)
	commandList->SetGraphicsRootConstantBufferView(3, directionalLightResource_->GetGPUVirtualAddress());

	//3Dモデルが割り当てられていれば描画する
	if (model_)
	{
		model_->Draw();
	}
}

void Object3d::SetModel(const std::string& filePath)
{
	//モデルを検索してセットする
	model_ = ModelManager::GetInstance()->FindModel(filePath);
}