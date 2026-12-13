#pragma once
#include <Windows.h>
#include <wrl.h>
#include "Model.h"
#include "ModelBase.h"
#include <map>
#include <string>
#include <memory>

class ModelManager
{
private:

	static ModelManager* instance;

	////SRVインデックスの開始番号
	//static uint32_t kSRVIndexTop;

	ModelManager() = default;
	~ModelManager() = default;
	ModelManager(ModelManager&) = default;
	ModelManager& operator=(ModelManager&) = default;

	ModelBase* modelBase = nullptr;

	//モデルデータ
	std::map<std::string, std::unique_ptr<Model>> models;

public:
	//シングルトンインスタンスの取得
	static ModelManager* GetInstance();
	//終了
	void Finalize();
	//初期化
	void Initialize(DirectXBasics* dxBasics);

	//3Dモデルの読み込み
	void LoadModel(const std::string& filePath);

	//モデルデータ取得関数
	Model* FindModel(const std::string& filePath);
};