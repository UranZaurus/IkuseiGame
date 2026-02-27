#include "Ikusei.h"
#include "Story.h"
#include "Enum.h"

PAGE_ID DrawURAStory_1st()
{

	if (PlayStory(URA_Story_1, URA_Story_1_Count))
	{
		return PAGE_ID::HONIKUSEI;
	}
		return PAGE_ID::URA_STORY_1;
}
