#include "UI/SoulWidgets.h"

#include "Components/Image.h"

void USoulInventorySlotsWidget::SetSlotIcon(const int32 SlotNumber, UTexture2D* Texture)
{
	UImage* const Icons[] = { Icon1, Icon2, Icon3, Icon4 };
	const int32 Index = SlotNumber - 1;
	if (Index >= 0 && Index < UE_ARRAY_COUNT(Icons) && Icons[Index])
	{
		Icons[Index]->SetBrushFromTexture(Texture);
	}
}
