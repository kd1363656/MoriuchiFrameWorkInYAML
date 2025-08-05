#pragma once

class GameObject;

class Component
{

public:

	Component         () = default;
	virtual ~Component() = default;

	class UniqueComponentBase;
	class MultipleComponentBase;
	
};