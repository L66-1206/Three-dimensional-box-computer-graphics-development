#include <CanvasTriangle.h>
#include <DrawingWindow.h>
#include <Utils.h>
#include <fstream>
#include <vector>
#include <glm/glm.hpp>
#include <CanvasPoint.h>
#include <Colour.h>
#include <CanvasTriangle.h>
#include <iostream>
#include <cmath>
#include <TextureMap.h>
#include <TexturePoint.h>
#include <ModelTriangle.h>

#define WIDTH 320
#define HEIGHT 240

/* Week2 Task2 */

std::vector<float> interpolateSingleFloats(float from, float to, int numberOfValues) {
	std::vector<float> v;
	float step = (to - from) / (numberOfValues - 1);
	for (int i = 0; i < numberOfValues; i++) {
		v.push_back(from);
		from = from + step;
	}

	return v;
}

/* Week2 Task3 */

std::vector<glm::vec3> interpolateThreeElementValues(glm::vec3 from, glm::vec3 to, int numberOfValues) {
	std::vector<glm::vec3> v;
	std::vector<float> steps;
	for (int i = 0; i < 3; i++) {
		steps.push_back((to[i] - from[i]) / (numberOfValues - 1));
	}
	for (int i = 0; i < numberOfValues; i++) {
		v.push_back(from);
		for (int a = 0; a < 3; a++) {
			from[a] = from[a] + steps[a];
		}
	}
	
	return v;
}

float imax(float x, float y) {
	if (x >= y) {
		return x;
	}
	return y;
}


Colour RandomColour() {

	Colour colour = Colour(rand() % 256, rand() % 256, rand() % 256);
	
	return colour;
}

/* Week3 Task3 */

void drawTLine(DrawingWindow& window, CanvasPoint from, CanvasPoint to, uint32_t lineColour) {
	/*window.clearPixels();*/

	float xDiff = to.x - from.x;
	float yDiff = to.y - from.y;
	float numberOfSteps = imax(abs(xDiff), abs(yDiff));
	float xStepSize = xDiff / numberOfSteps;
	float yStepSize = yDiff / numberOfSteps;

	for (float i = 0.0; i <= numberOfSteps; i++) {
		float x = from.x + (xStepSize * i);
		float y = from.y + (yStepSize * i);
		window.setPixelColour(round(x), round(y), lineColour);


	}
}

void drawTriangle(DrawingWindow& window, CanvasTriangle triangle, Colour lineColour) {
	
	uint32_t colour = (255 << 24) + (lineColour.red << 16) + (lineColour.green << 8) + lineColour.blue;

	drawTLine(window, triangle.v0(), triangle.v1(), colour);
	drawTLine(window, triangle.v1(), triangle.v2(), colour);
	drawTLine(window, triangle.v2(), triangle.v0(), colour);
	
}

/* Week3 Task2 */

void drawLine(DrawingWindow& window, CanvasPoint from, CanvasPoint to) {
	window.clearPixels();
	float xDiff = to.x - from.x;
	float yDiff = to.y - from.y;
	float numberOfSteps = imax(abs(xDiff), abs(yDiff));
	float xStepSize = xDiff / numberOfSteps;
	float yStepSize = yDiff / numberOfSteps;
	Colour temp_colour = Colour(255, 255, 255);
	uint32_t colour = (255 << 24) + (int(temp_colour.red) << 16) + (int(temp_colour.green) << 8) + int(temp_colour.blue);
	for (float i = 0.0; i <= numberOfSteps; i++) {
		float x = from.x + (xStepSize * i);
		float y = from.y + (yStepSize * i);
		window.setPixelColour(round(x), round(y), colour); 
	}
}


void draw(DrawingWindow& window) {
	window.clearPixels();
	for (size_t y = 0; y < window.height; y++) {
		for (size_t x = 0; x < window.width; x++) {
			float red = 255;
			float green = 255;
			float blue = 255;
			uint32_t colour = (255 << 24) + (int(red) << 16) + (int(green) << 8) + int(blue);
			window.setPixelColour(x, y, colour);
		}
	}
	/*window.clearPixels();
	glm::vec3 topLeft(255, 0, 0);        // red		
	glm::vec3 topRight(0, 0, 255);       // blue 
	glm::vec3 bottomRight(0, 255, 0);    // green
	glm::vec3 bottomLeft(255, 255, 0);   //yellow

	std::vector<glm::vec3> Left = interpolateThreeElementValues(topLeft, bottomLeft, HEIGHT);
	std::vector<glm::vec3> Right = interpolateThreeElementValues(topRight, bottomRight, HEIGHT);
	for (size_t y = 0; y < window.height; y++) {
		glm::vec3 LeftValue = Left[y];
		glm::vec3 RightValue = Right[y];
		std::vector <glm::vec3> Row = interpolateThreeElementValues(LeftValue, RightValue, WIDTH);
		for (size_t x = 0; x < window.width; x++) {
			//glm::vec3 colorValue = Row[x];
			float red = Row[x][0];
			float green = Row[x][1];
			float blue = Row[x][2];
			uint32_t colour = (255 << 24) + (int(red) << 16) + (int(green) << 8) + int(blue);
		window.setPixelColour(x, y, colour);
		}
	}*/
}


/* Week3 Task4 */

void fillTriangle(DrawingWindow& window, CanvasPoint p1, CanvasPoint p2, CanvasPoint p3, Colour fillColour) {
	if (p1.y > p2.y) std::swap(p1, p2);
	if (p1.y > p3.y) std::swap(p1, p3);
	if (p2.y > p3.y) std::swap(p2, p3);

	int totalHeight = p3.y - p1.y + 1;

	for (int i = 0; i < totalHeight; i++) {
		bool secondHalf = false;
		if (i > p2.y - p1.y || p2.y == p1.y) {
			secondHalf = true;
		}
		
		int segmentHeight;
		if (secondHalf) {
			segmentHeight = p3.y - p2.y;
		}
		else
			segmentHeight = p2.y - p1.y;

		float AStep = static_cast<float>(i) / totalHeight;
		float BStep = static_cast<float>(i - (secondHalf ? p2.y - p1.y : 0)) / segmentHeight;

		CanvasPoint A = CanvasPoint((p1.x + (p3.x - p1.x) * AStep), (p1.y + i));
		CanvasPoint B;
		if (secondHalf) {
			B = CanvasPoint((p2.x + (p3.x - p2.x) * BStep), (p2.y + i));
		}
		else
			B = CanvasPoint((p1.x + (p2.x - p1.x) * BStep), (p1.y + i));

		if (A.x > B.x) std::swap(A, B);

		uint32_t colour = (255 << 24) + (fillColour.red << 16) + (fillColour.green << 8) + fillColour.blue;

		for (int j = A.x; j <= B.x; j++) {
			window.setPixelColour(j, p1.y + i, colour);
		}
	}
}

/* Week3 Task4 */

void drawRandomFilledTriangle(DrawingWindow& window) {
	Colour fillColour = RandomColour();

	CanvasPoint point1, point2, point3;
	point1.x = rand() % WIDTH;
	point1.y = rand() % HEIGHT;

	point2.x = rand() % WIDTH;
	point2.y = rand() % HEIGHT;

	point3.x = rand() % WIDTH;
	point3.y = rand() % HEIGHT;

	fillTriangle(window, point1, point2, point3, fillColour);
}

		

	/*std::vector<float> result = interpolateSingleFloats(0, 255, WIDTH);
	for (size_t y = 0; y < window.height; y++) {
		for (size_t x = 0; x < window.width; x++) {
			float red = result[WIDTH - x];
			float green = result[WIDTH - x];
			float blue = result[WIDTH - x];
			uint32_t colour = (255 << 24) + (int(red) << 16) + (int(green) << 8) + int(blue);
			window.setPixelColour(x, y, colour);
		}
	
	}

}*/

void handleEvent(SDL_Event event, DrawingWindow &window) {
	if (event.type == SDL_KEYDOWN) {
		if (event.key.keysym.sym == SDLK_LEFT) std::cout << "LEFT" << std::endl;
		else if (event.key.keysym.sym == SDLK_RIGHT) std::cout << "RIGHT" << std::endl;
		else if (event.key.keysym.sym == SDLK_UP) std::cout << "UP" << std::endl;
		else if (event.key.keysym.sym == SDLK_DOWN) std::cout << "DOWN" << std::endl;
	} else if (event.type == SDL_MOUSEBUTTONDOWN) {
		window.savePPM("output.ppm");
		window.saveBMP("output.bmp");
	}
}

void printVec(glm::vec3 vector) {
	std::cout << "(" << vector.x << ", " << vector.y << ", " << vector.z << ")" << "\n";

}



/*Week3 Task5,6*/

//计算两点之间叉积
double crossProduct(const CanvasPoint A, const CanvasPoint B) {
	return A.x * B.y - A.y * B.x;
}

bool isInsideTriangle(CanvasPoint point, CanvasTriangle t) {
	//计算总三角形面积
	CanvasPoint v1v0 = { t.v1().x - t.v0().x, t.v1().y - t.v0().y};
	CanvasPoint v2v0 = { t.v2().x - t.v0().x, t.v2().y - t.v0().y};
	float TotalArea = 0.5 * std::abs(crossProduct(v1v0, v2v0));
	//计算三个小三角形面积
	CanvasPoint pointv0 = { point.x - t.v0().x, point.y - t.v0().y };
	CanvasPoint pointv1 = { point.x - t.v1().x, point.y - t.v1().y };
	CanvasPoint pointv2 = { point.x - t.v2().x, point.y - t.v2().y };
	float Area1 = 0.5 * std::abs(crossProduct(pointv0, pointv1));
	float Area2 = 0.5 * std::abs(crossProduct(pointv0, pointv2));
	float Area3 = 0.5 * std::abs(crossProduct(pointv1, pointv2));
	//如果三个小三角形面积等于大三角形面积 返回Ture 否则False
	return abs(TotalArea) == abs(Area1) + abs(Area2) + abs(Area3);
}
//找到三个点
float min_three(float f1, float f2, float f3) {
	float min = f1;
	if (f2 < min) {
		min = f2;
	}
	if (f3 < min) {
		min = f3;
	}
	return min;
}

float max_three(float f1, float f2, float f3) {
	float max = f1;
	if (f2 > max) {
		max = f2;
	}
	if (f3 > max) {
		max = f3;
	}
	return max;
}


TexturePoint CalculateTexture(int x, int y, const CanvasPoint v0, const CanvasPoint v1, const CanvasPoint v2, const TexturePoint t0, const TexturePoint t1, const TexturePoint t2) {
	// 任意P 在三角形v0v1v2内的重心坐标
	float alpha = ((v1.y - v2.y) * (x - v2.x) + (v2.x - v1.x) * (y - v2.y)) /
		((v1.y - v2.y) * (v0.x - v2.x) + (v2.x - v1.x) * (v0.y - v2.y));
	float beta = ((v2.y - v0.y) * (x - v2.x) + (v0.x - v2.x) * (y - v2.y)) /
		((v1.y - v2.y) * (v0.x - v2.x) + (v2.x - v1.x) * (v0.y - v2.y));
	float gamma = 1.0f - alpha - beta;

	float u = alpha * t0.x + beta * t1.x + gamma * t2.x;
	float v = alpha * t0.y + beta * t1.y + gamma * t2.y;

	// 返回纹理坐标
//    std::cout << "u:"<< u << "\n";
//    std::cout << "v:"<< v << "\n";
//    std::cout << std::endl;
	return TexturePoint(u, v);
}

uint32_t getPixelColor(const TexturePoint p, const TextureMap textureMap) {
	// 确认纹理坐标的合法性
	float u = p.x;
	float v = p.y;
	uint32_t pixel = (0 << 24) + (0 << 16) + (0 << 8) + 0;
	if (u >= 0.0f && u <= 1.0f && v >= 0.0f && v <= 1.0f) {
		// 计算出纹理坐标对应的像素位置
		int x = static_cast<int>(u * textureMap.width);
		int y = static_cast<int>(v * textureMap.height);

		int index = y * textureMap.width + x;

		// 获取pixels颜色
		if (index >= 0 && index < static_cast<int>(textureMap.pixels.size())) {
			pixel = textureMap.pixels[index];

		}
	}


	// 创建颜色对象并返回
	return pixel;
}

void filledByTexture(DrawingWindow& window, TextureMap textureMap, CanvasTriangle t, TexturePoint p0, TexturePoint p1, TexturePoint p2) {

	float minY = min_three(t.v0().y, t.v1().y, t.v2().y);
	float minX = min_three(t.v0().x, t.v1().x, t.v2().x);
	float maxY = max_three(t.v0().y, t.v1().y, t.v2().y);
	float maxX = max_three(t.v0().x, t.v1().x, t.v2().x);
	for (int y = minY; y <= maxY; y++) {
		for (int x = minX; x <= maxX; x++) {
			if (isInsideTriangle(CanvasPoint(x, y), t)) {
				// calculate texture coordinates
				TexturePoint textureCoord = CalculateTexture(x, y, t.v0(), t.v1(), t.v2(), p0, p1, p2);

				// get color from texture
				uint32_t colour = getPixelColor(textureCoord, textureMap);
				window.setPixelColour(x, y, colour);

			}
		}
	}

}



/*Week4 Task2*/





int main(int argc, char *argv[]) {

	/*std::vector<float> result;
	result = interpolateSingleFloats(2.2, 8.5, 7);
	for (size_t i = 0; i < result.size(); i++) std::cout << result[i] << " ";
	std::cout << std::endl;
	glm::vec3 from(1.0, 4.0, 9.2);
	glm::vec3 to(4.0, 1.0, 9.8);

	std::vector<glm::vec3> vres = interpolateThreeElementValues(from, to, 4);

	for (size_t i = 0; i < vres.size(); i++) {
		printVec(vres[i]);
	}

	std::cout << std::endl;*/
	
	
	
	/*CanvasPoint mid = CanvasPoint((WIDTH - 1) / 2, (HEIGHT - 1) / 2);
	CanvasPoint TLC = CanvasPoint(0, 0);
	CanvasPoint TRC = CanvasPoint((WIDTH-1), 0);
	CanvasPoint MT = CanvasPoint((WIDTH-1) / 2, 0);
	CanvasPoint MB = CanvasPoint((WIDTH-1) / 2, (HEIGHT-1));
	CanvasPoint W_13 = CanvasPoint((WIDTH-1) /3, (HEIGHT-1) / 2);
	CanvasPoint W_23 = CanvasPoint((WIDTH-1) * 2 / 3, (HEIGHT-1) / 2);*/

	
	
	TextureMap textureMap = TextureMap("/mnt/d/COMS30020/COMS30020_CG/RedNoise/src/texture.ppm");
	

	DrawingWindow window = DrawingWindow(WIDTH, HEIGHT, false);
	SDL_Event event;

	CanvasPoint v0 = CanvasPoint(160,10);
    CanvasPoint v1 = CanvasPoint(300,230);
    CanvasPoint v2 = CanvasPoint(10,150);
    TexturePoint p1 = TexturePoint((float)195/textureMap.width,(float)5/textureMap.height);
    TexturePoint p2 = TexturePoint((float)395/textureMap.width,(float)380/textureMap.height);
    TexturePoint p3 = TexturePoint((float)65/textureMap.width,(float)330/textureMap.height);
    filledByTexture(window,textureMap,CanvasTriangle(v0,v1,v2),p1,p2,p3);
    drawTriangle(window,CanvasTriangle(v0,v1,v2),Colour(255,255,255));

	std::cout << std::endl;
	while (true) {
		// We MUST poll for events - otherwise the window will freeze !
		if (window.pollForInputEvents(event)) handleEvent(event, window);
		draw(window);
		
		
		/*if (getchar() == 'u') {
			Colour lineColour = RandomColour();

			CanvasPoint point1, point2, point3;
			point1.x = rand() % WIDTH;
			point1.y = rand() % HEIGHT;

			point2.x = rand() % WIDTH;
			point2.y = rand() % HEIGHT;

			point3.x = rand() % WIDTH;
			point3.y = rand() % HEIGHT;

			CanvasTriangle triangle;
			triangle.v0() = point1;
			triangle.v1() = point2;
			triangle.v2() = point3;

			drawTriangle(window, triangle, lineColour);
		}*/
		
		
		//if (getchar() == 'f') {
			
		//	drawRandomFilledTriangle(window);
		//}
		
		//rawLine(window, TLC, mid);
		//drawLine(window, mid, TRC);
		//drawLine(window, MT, MB);
		//drawLine(window, W_13, W_23);
		
		
		// Need to render the frame at the end, or nothing actually gets shown on the screen !
		window.renderFrame();
	}
	
}



