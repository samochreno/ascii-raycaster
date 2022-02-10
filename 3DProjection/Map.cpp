#include "Map.h"

#include <vector>
#include <string>

#include "Game.h"
#include "Rect.h"
#include "Physics2D.h"

namespace Map
{
	const std::vector<std::string> map =
	{
		"XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX",
		"X                            X",
		"X                            X",
		"X                            X",
		"X                            X",
		"XXXXXXXXXXXXX          XXXXXXX",
		"X                            X",
		"X                            X",
		"X                            X",
		"X        X                   X",
		"X        X                   X",
		"X        X                   X",
		"X        X                   X",
		"X        X       XXXXXXXXXXXXX",
		"X        X                   X",
		"X        X                   X",
		"X        X                   X",
		"X                            X",
		"X                            X",
		"X           XXXXXXXXXX       X",
		"X                            X",
		"X                            X",
		"X                            X",
		"XXXXXXXXXXXX                 X",
		"X                            X",
		"X                            X",
		"X                            X",
		"X                            X",
		"X                   XXXXXXXXXX",
		"X                            X",
		"XXXXXXXXXXXXXXXXXXXXXXXXXXXXXX",
	};

	void init()
	{
		size_t mapSize = map.size();
		for (size_t i = 0; i < mapSize; i++)
		{
			for (size_t j = 0; j < map[i].length(); j++)
			{
				if (map[i][j] != ' ')
				{
					Physics2D::collidableRects.push_back(new Rect(
						Vector2((double)i, (double)j),
						Vector2(1, 1)
					));
				}
			}
		}
	}
}