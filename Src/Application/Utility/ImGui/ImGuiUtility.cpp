#include "ImGuiUtility.h"

bool ImGuiUtility::SelectFolderPath(const char* Label, std::string& FolderPath)
{
	std::string label_ = std::format("{} : {}" , Label , FolderPath);

	if (ImGui::Button((label_.c_str())))
	{
		std::string defPath_ = CommonConstant::ASSET_FOLDER_PATH;

		if (Application::Instance().GetWindow().OpenFileDialog(defPath_))
		{
			// 変更したファイルパスを取得して変数に代入
			FolderPath = defPath_;
			return true;
		}
	}

	return false;
}

void ImGuiUtility::BitShiftComboSelector(const char* Label, uint32_t& Flag, const std::vector<CommonStruct::BitShiftList>& List)
{
	ImGui::PushID(&List);

	if (ImGui::BeginCombo(Label , Label))
	{
		for (const auto& item_ : List)
		{
			bool isSelected_ = (Flag & item_.type);

			if (ImGui::Checkbox(item_.label , &isSelected_))
			{
				if (isSelected_)
				{
					Flag |= item_.type;
				}
				else
				{
					Flag &= ~item_.type;
				}
			}
		}
		ImGui::EndCombo();
	}

	ImGui::PopID();
}
void ImGuiUtility::BitShiftRadioButtonSelector(const char* Label, uint32_t& Flag, const std::vector<CommonStruct::BitShiftList>& List)
{
	ImGui::PushID(&List);

	if (ImGui::BeginCombo(Label , Label))
	{
		for (const auto& item_ : List)
		{
			bool isSelected_ = Flag == item_.type;

			if (ImGui::RadioButton(item_.label , isSelected_))
			{
				Flag = item_.type;
			}
		}
		ImGui::EndCombo();
	}

	ImGui::PopID();
}

void ImGuiUtility::DirectionComboSelector(const char* Label, Math::Vector3& Direction)
{
	ImGui::PushID(&DIRECTION_LIST);

	bool isChanged_ = false;

	if (ImGui::BeginCombo(Label, Label))
	{
		for (const auto& item_ : DIRECTION_LIST)
		{
			bool isSelected_ = (Direction == item_.directionType);

			if (ImGui::Checkbox(item_.label, &isSelected_))
			{
				if (isSelected_)
				{
					Direction += item_.directionType;
					isChanged_ = true;
				}
				else
				{
					Direction -= item_.directionType;
					isChanged_ = true;
				}
			}
		}
		ImGui::EndCombo();
	}

	ImGui::PopID();

	// 方向は正規化して扱うことが多いので"1 ~ 0"に固定しておく
	if (isChanged_)
	{
		Direction.x = std::clamp(Direction.x , Math::Vector3::Left.x     , Math::Vector3::Right.x   );
		Direction.y = std::clamp(Direction.y , Math::Vector3::Down.y     , Math::Vector3::Up.y      );
		Direction.z = std::clamp(Direction.z , Math::Vector3::Forward.z  , Math::Vector3::Backward.z);
	}
}

void ImGuiUtility::DrawSeparate()
{
	ImGui::Spacing  ();
	ImGui::Separator();
	ImGui::Spacing  ();
}

const char* ImGuiUtility::ConvertEnumListToString(const uint32_t& Flag, const std::vector<CommonStruct::BitShiftList>& List)
{
	for (const auto& list_ : List)
	{
		if (Flag == list_.type)
		{
			return list_.label;
		}
	}

	return CommonConstant::STRING_UNKNOWN;
}