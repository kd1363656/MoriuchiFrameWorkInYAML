#pragma once

class ImGuiWindowBase
{
public:

	ImGuiWindowBase         () = default;
	virtual ~ImGuiWindowBase() = default;

	virtual uint32_t GetTypeID() const = 0;

	virtual void Init() { /* 必要に応じてオーバーライドしてください */ }

	virtual void Update() = 0;

};

// 本来なら"typeid"でもダウンキャストの方法があるが文字列比較のため
// デバックウィンドをでゲームが遅くなってほしくないためテンプレートの特殊化を使ったダウンキャストにしました
class ImGuiWindowID
{

public:

	template <class ImGuiWindowType>
		requires std::derived_from<ImGuiWindowType, ImGuiWindowBase>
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