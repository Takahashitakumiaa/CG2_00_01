#pragma once
#include <Windows.h>
#include <wrl.h>
#include "DirectXBasics.h"

class ModelBase
{
private:
	DirectXBasics* dxBase_;

public:
	void Initialize(DirectXBasics* dxBase);

	DirectXBasics* GetDxBase()const { return dxBase_; }
};