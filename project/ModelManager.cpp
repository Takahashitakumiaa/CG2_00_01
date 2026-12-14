#include "ModelManager.h"

using namespace Microsoft::WRL;

ModelManager* ModelManager::instance = nullptr;

ModelManager* ModelManager::GetInstance()
{
	if (instance == nullptr)
	{
		instance = new ModelManager;
	}

	return instance;
}

void ModelManager::Finalize()
{
	delete modelBase;
	modelBase = nullptr;

	delete instance;
	instance = nullptr;
}

void ModelManager::Initialize(DirectXBasics* dxBasics)
{
	modelBase = new ModelBase;
	modelBase->Initialize(dxBasics);
}

void ModelManager::LoadModel(const std::string& filePath)
{
	//読み込み済みモデルを検索
	if (models.contains(filePath))
	{
		//読み込み済みなら早期return
		return;
	}

	//モデルの生成とファイルの読み込み、初期化
	std::unique_ptr<Model> model = std::make_unique<Model>();
	model->Initialize(modelBase, "resources", filePath);

	//モデルをmapコンテナに格納する
	models.insert(std::make_pair(filePath, std::move(model)));
}

Model* ModelManager::FindModel(const std::string& filePath)
{
	//読み込み済みモデルを検索
	if (models.contains(filePath))
	{
		//読み込み済みモデルを戻り値としてreturn
		return models.at(filePath).get();
	}

	//ファイル名一致無し
	return nullptr;
}