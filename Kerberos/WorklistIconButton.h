#pragma once
#include <XTToolkitPro.h>
#include <vector>

class CWorklistIconButton : public CXTPButton
{
public:
	void SetWorklistIcon(UINT resourceId, LPCTSTR tooltip)
	{
		if (::FindResource(AfxGetResourceHandle(), MAKEINTRESOURCE(resourceId), RT_GROUP_ICON) != NULL)
		{
			SetIcon(CSize(20, 20), resourceId, 0U, FALSE);
			SetTextImageRelation(xtpButtonImageBeforeText);
			SetImageGap(5);
		}

		SetTooltip(tooltip);
		Invalidate(FALSE);
	}
};

// The result is ordered from right to left: Reset, Capture, Search.
inline void LayoutWorklistSearchButtons(const CRect& row, int gap, std::vector<CRect>& positions)
{
	const int preferredWidth = 100;
	const int preferredHeight = 44;
	const int width = max(0, min(preferredWidth, (row.Width() - 4 * gap) / 3));
	const int height = max(0, min(preferredHeight, row.Height() - 2 * gap));
	const int top = row.top + (row.Height() - height) / 2;

	positions.clear();
	int right = row.right - gap;
	for (int i = 0; i < 3; ++i)
	{
		positions.emplace_back(right - width, top, right, top + height);
		right -= width + gap;
	}
}
