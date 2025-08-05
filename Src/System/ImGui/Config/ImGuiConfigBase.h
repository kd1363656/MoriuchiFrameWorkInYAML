#pragma once

class ImGuiConfigBase
{

public:

	ImGuiConfigBase         () = default;
	virtual ~ImGuiConfigBase() = default;

	virtual uint32_t GetTypeID() const = 0;

	virtual void Init  () { /* 必要に応じてオーバーライドしてください */ }

	virtual void Update() { /* 必要に応じてオーバーライドしてください */ }

	virtual void Release() { /* 必要に応じてオーバーライドしてください */ }

	virtual void LoadFile() = 0;

	virtual void SaveFile() = 0;

};

class ImGuiConfigID
{

public:

	template <class ImGuiConfigType>
		requires std::derived_from<ImGuiConfigType, ImGuiConfigBase>
	static inline uint32_t GetTypeID()
	{
		static uint32_t id_ = GenerateTypeID();
		return id_;
	}

private:

	static inline uint32_t GenerateTypeID()
	{
		static uint32_t id_ = 0u;
		return id_++;
	}

};