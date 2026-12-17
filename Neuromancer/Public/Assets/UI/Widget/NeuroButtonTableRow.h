// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NeuroBaseButton.h"
#include "Slate/SObjectTableRow.h"

class STableViewBase;


template<typename ItemType>
class SNeuroButtonTableRow : public SObjectTableRow<ItemType>
{
public:

	SLATE_BEGIN_ARGS(SNeuroButtonTableRow<ItemType>)
		: _bAllowDragging(false)
		, _bAllowDragDrop(false)
		, _bAllowKeepPreselectedItems(false)
	{}

	SLATE_ARGUMENT(bool, bAllowDragging)
	SLATE_ARGUMENT(bool, bAllowDragDrop)
	SLATE_ARGUMENT(bool, bAllowKeepPreselectedItems)

	SLATE_EVENT(FOnRowHovered, OnHovered)
	SLATE_EVENT(FOnRowHovered, OnUnhovered)

	SLATE_EVENT(FOnObjectRowCanAcceptDrop, OnRowCanAcceptDrop)
	SLATE_EVENT(FOnObjectRowAcceptDrop, OnRowAcceptDrop)
	SLATE_EVENT(FOnObjectRowDragDetected, OnRowDragDetected)
	SLATE_EVENT(FOnObjectRowDragEnter, OnRowDragEnter)
	SLATE_EVENT(FOnObjectRowDragLeave, OnRowDragLeave)
	SLATE_EVENT(FOnObjectRowDragCancelled, OnRowDragCancelled)

	SLATE_DEFAULT_SLOT(FArguments, Content)

SLATE_END_ARGS()


	void Construct(
		const FArguments& InArgs,
		const TSharedRef<STableViewBase>& OwnerTable,
		UUserWidget& InChildWidget,
		UListViewBase* InOwnerListView)
	{
		SObjectTableRow<ItemType>::Construct(
			typename SObjectTableRow<ItemType>::FArguments()
			.bAllowDragging(InArgs._bAllowDragging)
			.bAllowDragDrop(InArgs._bAllowDragDrop)
			.bAllowKeepPreselectedItems(InArgs._bAllowKeepPreselectedItems)
			.OnHovered(InArgs._OnHovered)
			.OnUnhovered(InArgs._OnUnhovered)
			[
				InArgs._Content.Widget
			],
			OwnerTable,
			InChildWidget,
			InOwnerListView
		);
	}
	
		
	virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override
	{
		if (InKeyEvent.GetKey() == EKeys::Enter
			|| InKeyEvent.GetKey() == EKeys::SpaceBar
			|| InKeyEvent.GetKey() == EKeys::Gamepad_FaceButton_Bottom)
		{
			HandleButtonClicked();
			return FReply::Handled();
		}

		return SObjectTableRow<ItemType>::OnKeyDown(MyGeometry, InKeyEvent);
	}


protected:
	virtual void InitializeObjectRow() override
	{
		SObjectTableRow<ItemType>::InitializeObjectRow();

		UNeuroBaseButton* Button =
			Cast<UNeuroBaseButton>(this->WidgetObject);

		if (!Button)
		{
			return;
		}

		Button->OnClicked().AddSP(
			this,
			&SNeuroButtonTableRow::HandleButtonClicked
		);
		
		Button->OnHovered().AddSP(
			this,
			&SNeuroButtonTableRow::HandleButtonHovered
		);

		Button->OnUnhovered().AddSP(
			this,
			&SNeuroButtonTableRow::HandleButtonUnhovered
		);
		
		Button->OnIsSelectedChanged().AddSP(this, &SNeuroButtonTableRow::HandleButtonSelectionChanged);
		
		if (this->IsItemSelectable())
		{
			const bool bIsItemSelected = this->IsItemSelected();
			if (bIsItemSelected != Button->GetSelected())
			{
				Button->SetSelectedInternal(bIsItemSelected, false);
			}
		}
	}
	
	virtual void ResetObjectRow() override
	{
		SObjectTableRow<ItemType>::ResetObjectRow();
		
		if (UNeuroBaseButton* Button = Cast<UNeuroBaseButton>(this->WidgetObject))
		{
			Button->OnClicked().RemoveAll(this);
			Button->OnPressed().RemoveAll(this);
			Button->OnReleased().RemoveAll(this);
			Button->OnHovered().RemoveAll(this);
			Button->OnUnhovered().RemoveAll(this);
			
		}
	}
	
	virtual void DetectItemSelectionChanged() override
	{
		SObjectTableRow<ItemType>::DetectItemSelectionChanged();
		TSharedRef<ITypedTableView<ItemType>> OwnerTable = this->OwnerTablePtr.Pin().ToSharedRef();
		if (const TObjectPtrWrapTypeOf<ItemType>* MyItemPtr = this->GetItemForThis(OwnerTable))
		{
			const UNeuroBaseButton* NeuroButton = Cast<UNeuroBaseButton>(this->WidgetObject);
			const bool bIsItemSelected = OwnerTable->Private_IsItemSelected(*MyItemPtr);
			if (NeuroButton && NeuroButton->GetSelected() != bIsItemSelected)
			{
				OnItemSelectionChanged(bIsItemSelected);
			}
		}
	}
	
	virtual void OnItemSelectionChanged(bool bIsSelected) override
	{
		SObjectTableRow<ItemType>::OnItemSelectionChanged(bIsSelected);
		if (UNeuroBaseButton* Button = Cast<UNeuroBaseButton>(this->WidgetObject))
		{
			Button->SetSelectedInternal(bIsSelected, true);
			
			if (bIsSelected)
			{
				Button->SetFocus();
			}
		}
	}


private:	
	void HandleButtonClicked()
	{
		TSharedRef<ITypedTableView<ItemType>> Owner =
			this->OwnerTablePtr.Pin().ToSharedRef();

		if (auto MyItem = this->GetItemForThis(Owner))
		{
			Owner->Private_OnItemClicked(*MyItem);
		}
	}
	
	void HandleButtonHovered()
	{
		this->OnHovered.ExecuteIfBound(*this->WidgetObject);
	}
	
	void HandleButtonUnhovered()
	{
		this->OnUnhovered.ExecuteIfBound(*this->WidgetObject);
	}
	
	void HandleButtonSelectionChanged(bool bIsButtonSelected)
	{
		const ESelectionMode::Type SelectionMode = this->GetSelectionMode();
		if (ensure(SelectionMode != ESelectionMode::None) && bIsButtonSelected != this->IsItemSelected())
		{
			TSharedRef<ITypedTableView<ItemType>> OwnerTable = this->OwnerTablePtr.Pin().ToSharedRef();

			if (const TObjectPtrWrapTypeOf<ItemType>* MyItemPtr = this->GetItemForThis(OwnerTable))
			{
				if (bIsButtonSelected)
				{
					if (SelectionMode != ESelectionMode::Multi)
					{
						OwnerTable->Private_ClearSelection();
					}
					OwnerTable->Private_SetItemSelection(*MyItemPtr, true, true);
				}
				else
				{
					OwnerTable->Private_SetItemSelection(*MyItemPtr, false, true);
				}

				OwnerTable->Private_SignalSelectionChanged(ESelectInfo::Direct);
			}
		}
	}
	

private:
	ItemType Item;
};
