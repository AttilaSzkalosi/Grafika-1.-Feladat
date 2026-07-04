//=============================================================================================
// Mintaprogram: Zöld háromszög. Ervenyes 2019. osztol.
//
// A beadott program csak ebben a fajlban lehet, a fajl 1 byte-os ASCII karaktereket tartalmazhat, BOM kihuzando.
// Tilos:
// - mast "beincludolni", illetve mas konyvtarat hasznalni
// - faljmuveleteket vegezni a printf-et kiveve
// - Mashonnan atvett programresszleteket forrasmegjeloles nelkul felhasznalni es
// - felesleges programsorokat a beadott programban hagyni!!!!!!! 
// - felesleges kommenteket a beadott programba irni a forrasmegjelolest kommentjeit kiveve
// ---------------------------------------------------------------------------------------------
// A feladatot ANSI C++ nyelvu forditoprogrammal ellenorizzuk, a Visual Studio-hoz kepesti elteresekrol
// es a leggyakoribb hibakrol (pl. ideiglenes objektumot nem lehet referencia tipusnak ertekul adni)
// a hazibeado portal ad egy osszefoglalot.
// ---------------------------------------------------------------------------------------------
// A feladatmegoldasokban csak olyan OpenGL fuggvenyek hasznalhatok, amelyek az oran a feladatkiadasig elhangzottak 
// A keretben nem szereplo GLUT fuggvenyek tiltottak.
//
// NYILATKOZAT
// ---------------------------------------------------------------------------------------------
// Nev    : Szkalosi Attila
// Neptun : ******
// ---------------------------------------------------------------------------------------------
// ezennel kijelentem, hogy a feladatot magam keszitettem, es ha barmilyen segitseget igenybe vettem vagy
// mas szellemi termeket felhasznaltam, akkor a forrast es az atvett reszt kommentekben egyertelmuen jeloltem.
// A forrasmegjeloles kotelme vonatkozik az eloadas foliakat es a targy oktatoi, illetve a
// grafhazi doktor tanacsait kiveve barmilyen csatornan (szoban, irasban, Interneten, stb.) erkezo minden egyeb
// informaciora (keplet, program, algoritmus, stb.). Kijelentem, hogy a forrasmegjelolessel atvett reszeket is ertem,
// azok helyessegere matematikai bizonyitast tudok adni. Tisztaban vagyok azzal, hogy az atvett reszek nem szamitanak
// a sajat kontribucioba, igy a feladat elfogadasarol a tobbi resz mennyisege es minosege alapjan szuletik dontes.
// Tudomasul veszem, hogy a forrasmegjeloles kotelmenek megsertese eseten a hazifeladatra adhato pontokat
// negativ elojellel szamoljak el es ezzel parhuzamosan eljaras is indul velem szemben.
//=============================================================================================
#include "framework.h"

// vertex shader in GLSL: It is a Raw string (C++11) since it contains new line characters
const char * const vertexSource = R"(
	#version 330
	precision highp float;		// normal floats, makes no difference on desktop computers

	
	layout(location = 0) in vec2 vp;	// Varying input: vp = vertex position is expected in attrib array 0

	void main() {
		gl_Position = vec4(vp, 0, 1);
	}
)";

// fragment shader in GLSL
const char * const fragmentSource = R"(
	#version 330
	precision highp float;	// normal floats, makes no difference on desktop computers
	
	uniform vec3 color;		// uniform variable, the color of the primitive
	out vec4 outColor;		// computed color of the current pixel

	void main() {
		outColor = vec4(color, 1);	// computed color is the color of the primitive
	}
)";


GPUProgram gpuProgram; // vertex and fragment shaders

class PointCollection
{
	unsigned int vao, vbo;
	std::vector<float> vertex_data;
public:	
	void create()
	{
		glGenVertexArrays(1, &vao);	// get 1 vao id
		glBindVertexArray(vao);		// make it active

		glGenBuffers(1, &vbo);	// Generate 1 buffer


		glEnableVertexAttribArray(0);  // AttribArray 0
		glVertexAttribPointer(0,       // vbo -> AttribArray 0
			2, GL_FLOAT, GL_FALSE, // two floats/attrib, not fixed-point
			0, NULL); 		     // stride, offset: tightly packed

		//create program for the GPU
		gpuProgram.create(vertexSource, fragmentSource, "outColor");
	}

	float getelement(int i)
	{
		return vertex_data[i];
	}

	void add(float x, float y)
	{
		glBindVertexArray(vao);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		vertex_data.push_back(x);
		vertex_data.push_back(y);
		printf("Point %3.2f, %3.2f added \n", x, y);
		glBufferData(GL_ARRAY_BUFFER, 	// Copy to GPU target
			vertex_data.size() * sizeof(float),  // # bytes
			&vertex_data[0],	      	// address
			GL_DYNAMIC_DRAW);	// we do not change later

		glEnableVertexAttribArray(0);  // AttribArray 0
		glVertexAttribPointer(0,       // vbo -> AttribArray 0
			2, GL_FLOAT, GL_FALSE, // two floats/attrib, not fixed-point
			0, NULL); 		     // stride, offset: tightly packed

	}

	void draw() {
		int location = glGetUniformLocation(gpuProgram.getId(), "color");
		glUniform3f(location, 1.0f, 0.0f, 0.0f); // 3 floats
		glPointSize(10);
		glBindVertexArray(vao);  // Draw call
		glDrawArrays(GL_POINTS, 0 /*startIdx*/, vertex_data.size()/2 /*# Elements*/);
	}

	void update() {
		glBindBuffer(GL_ARRAY_BUFFER, vbo);

		glBufferData(GL_ARRAY_BUFFER, 	// Copy to GPU target
			vertex_data.size() * sizeof(float),  // # bytes
			&vertex_data[0],	      	// address
			GL_DYNAMIC_DRAW);	// we change later
		glutPostRedisplay();
	}

	int selectP(float x, float y) {
		for (int i = 0; i < vertex_data.size(); i += 2) {
			if (vertex_data[i] - 0.03f <= x && x <= vertex_data[i] + 0.03f && vertex_data[i + 1] - 0.03f <= y && y <= vertex_data[i + 1] + 0.03f) {
				return i;
			}
		}
		return -1;
	}

	
};

class Line {
	unsigned int vao, vbo;
	std::vector<float> normal_vector; //n(A, B)
	std::vector<float> points;
public:
	
	vec2 intersectionP(int i, int j) {

		float a1 = normal_vector[i * 2];
		float b1 = normal_vector[i * 2 + 1];
		float x1 = points[i * 4];
		float y1 = points[i * 4 + 1];

		float a2 = normal_vector[j * 2];
		float b2 = normal_vector[j * 2 + 1];
		float x2 = points[j * 4];
		float y2 = points[j * 4 + 1];

		float c1 = a1 * x1 + b1 * y1;
		float c2 = a2 * x2 + b2 * y2;

		float divider = b1 * a2 - a1 * b2;

		if (fabs(divider) < 1e-6) {
			return vec2(-2, -2);
		}

		float x = (b1 * c2 - b2 * c1) / divider;

		float y;
		if (fabs(b1) < 1e-6) { 
			y = (c2 - a2 * x) / b2;
		}
		else {
			y = (c1 - a1 * x) / b1;
		}

		return vec2(x, y);
	}

	int selectL(float x, float y) {
		int i = 0;
		int numLines = normal_vector.size() / 2; 

		for (i = 0; i < numLines; i++)
		{
			
			if (i * 4 + 1 >= points.size()) {
				break; 
			}

			
			if (normal_vector[i * 2] * (x - points[i * 4]) + normal_vector[i * 2 + 1] * (y - points[i * 4 + 1]) <= 0.01 &&
				normal_vector[i * 2] * (x - points[i * 4]) + normal_vector[i * 2 + 1] * (y - points[i * 4 + 1]) >= -0.01)
			{
				return i;  
			}
		}
		return -1;  
	}

	void move(float x, float y, int i) {
		glBindVertexArray(vao);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);

		float a = normal_vector[i*2];
		float b = normal_vector[i*2 + 1];

		if (a == 0) //ha vízszintes
		{
			points[i * 4] = (-1.0f);
			points[i * 4 +1] = (y);
			points[i * 4 +2] = (1.0f);
			points[i * 4 +3] = (y);
		}
		else if (b == 0) //ha fuggoleges			
		{
			points[i * 4] = (x);
			points[i * 4 +1] = (-1.0f);
			points[i * 4 +2] = (x);
			points[i * 4 +3] = (1.0f);
		}
		else
		{
			float temp;
			bool found = false;
			//y=1
			temp = x + (1 - y) / (a/(-1*b));
			if (temp <= 1.0f && temp >= -1.0f)
			{
				points[i * 4] = (temp);
				points[i * 4 +1] = (1.0f);
				found = true;
			}
			//y=-1
			temp = x + (-1 - y) / (a / (-1 * b));
			if (temp <= 1.0f && temp >= -1.0f)
			{
				if (found)
				{
					points[i * 4 + 2] = (temp);
					points[i * 4 + 3] = (-1.0f);
				}
				else {
					points[i * 4] = (temp);
					points[i * 4 + 1] = (-1.0f);
					found = true;
				}
			}
			//x=-1
			temp = y + (-1 - x) * (a / (-1 * b));
			if (temp < 1.0f && temp > -1.0f)
			{
				if (found)
				{
					points[i * 4 + 2] = (-1.0f);
					points[i * 4 + 3] = (temp);
				}
				else
				{
					points[i * 4] = (-1.0f);
					points[i * 4 + 1] = (temp);
				}
			}
			//x=1
			temp = y + (1 - x) * (a / (-1 * b));
			if (temp < 1.0f && temp > -1.0f)
			{
				points[i * 4 + 2] = (1.0f);
				points[i * 4 + 3] = (temp);
			}

		}
		glBufferData(GL_ARRAY_BUFFER, 	// Copy to GPU target
			points.size() * sizeof(float),  // # bytes
			&points[0],	      	// address
			GL_DYNAMIC_DRAW);	// we change later

		glEnableVertexAttribArray(0);  // AttribArray 0
		glVertexAttribPointer(0,       // vbo -> AttribArray 0
			2, GL_FLOAT, GL_FALSE, // two floats/attrib, not fixed-point
			0, NULL); 		     // stride, offset: tightly packed
	}

	void add(float x1, float y1, float x2, float y2)
	{
		glBindVertexArray(vao);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		//normal vektor A es B szamolasa
		float a = (y1 - y2);
		float b = (-1.0f * (x1 - x2));
		normal_vector.push_back(a); 
		normal_vector.push_back(b);
		
			if (a == 0) //ha vízszintes
			{
				points.push_back(-1.0f);
				//((-1 * (a * (-1 - x1))) / b) - y1 = y1
				points.push_back(y1);
				points.push_back(1.0f);
				points.push_back(y1);
			}
			else if (b == 0) //ha fuggoleges			
			{
				points.push_back(x1);
				points.push_back(-1.0f);
				points.push_back(x1);
				points.push_back(1.0f);
			}
			else
			{
				float temp;
				//y=1
				temp = x1 + (1 - y1) * (x2 - x1) / (y2 - y1);
				if (temp <= 1.0f && temp >= -1.0f)
				{
					points.push_back(temp);
					points.push_back(1.0f);
				}
				//y=-1
				temp = x1 + (-1 - y1) * (x2 - x1) / (y2 - y1);
				if (temp <= 1.0f && temp >= -1.0f)
				{
					points.push_back(temp);
					points.push_back(-1.0f);
				}
				//x=-1
				temp = y1 + (-1 - x1) * (y2 - y1) / (x2 - x1);
				if (temp < 1.0f && temp > -1.0f)
				{
					points.push_back(-1.0f);
					points.push_back(temp);
				}
				//x=1
				temp = y1 + (1 - x1) * (y2 - y1) / (x2 - x1);
				if (temp < 1.0f && temp > -1.0f)
				{
					points.push_back(1.0f);
					points.push_back(temp);
				}
				
			}

			printf("Implicit: %.2f x + %.2f y + %.2f = 0\n", a, b, -(a * x1 + b * y1));
			printf("Parametric: r(t) = (%.2f, %.2f) + (%.2f, %.2f)t\n", x1, y1, -b, a);

		glBufferData(GL_ARRAY_BUFFER, 	// Copy to GPU target
			points.size() * sizeof(float),  // # bytes
			&points[0],	      	// address
			GL_DYNAMIC_DRAW);	// we change later

		glEnableVertexAttribArray(0);  // AttribArray 0
		glVertexAttribPointer(0,       // vbo -> AttribArray 0
			2, GL_FLOAT, GL_FALSE, // two floats/attrib, not fixed-point
			0, NULL); 		     // stride, offset: tightly packed
	}

	void draw() {
		int location = glGetUniformLocation(gpuProgram.getId(), "color");
		glUniform3f(location, 0.0f, 1.0f, 1.0f); // 3 floats

		glLineWidth(3);
		glBindVertexArray(vao);  // Draw call
		glDrawArrays(GL_LINES, 0 /*startIdx*/, points.size() / 2 /*# Elements*/);
	}
	
	void create()
	{
		glGenVertexArrays(1, &vao);	// get 1 vao id
		glBindVertexArray(vao);		// make it active

		glGenBuffers(1, &vbo);	// Generate 1 buffer


		glEnableVertexAttribArray(0);  // AttribArray 0
		glVertexAttribPointer(0,       // vbo -> AttribArray 0
			2, GL_FLOAT, GL_FALSE, // two floats/attrib, not fixed-point
			0, NULL); 		     // stride, offset: tightly packed

		//create program for the GPU
		gpuProgram.create(vertexSource, fragmentSource, "outColor");
	}

	void update() {
		glBindBuffer(GL_ARRAY_BUFFER, vbo);

		glBufferData(GL_ARRAY_BUFFER, 	// Copy to GPU target
			points.size() * sizeof(float),  // # bytes
			&points[0],	      	// address
			GL_DYNAMIC_DRAW);	// we change later
		glutPostRedisplay();
	}
};


PointCollection points;
Line lines;

// Initialization, create an OpenGL context
void onInitialization() {
	glViewport(0, 0, windowWidth, windowHeight);
	points.create();
	points.update();
	lines.create();
	lines.update();
	//lines.add(-0.1, 0.1, -0.2, 0.2); lines.update();
}


// Window has become invalid: Redraw
void onDisplay() {
	glClearColor(0.2, 0.2, 0.2, 0);     // background color
	glClear(GL_COLOR_BUFFER_BIT); // clear frame buffer

	lines.draw();
	points.draw();
	
	glutSwapBuffers(); // exchange buffers for double buffering
}

enum Status
{
	point,
	line,
	move_line,
	intersection_point
};

Status s = point;

// Key of ASCII code pressed
void onKeyboard(unsigned char key, int pX, int pY) {
	if (key == 'p') {
		s = point;
		printf("Status: point\n");
	}
	if (key == 'l') {
		s = line;
		printf("Status: line\n");
	}
	if (key == 'm') {
		s = move_line;
		printf("Status: move line\n");
	}
	if (key == 'i') {
		s = intersection_point;
		printf("Status: intersection point\n");
	}

}

// Key of ASCII code released
void onKeyboardUp(unsigned char key, int pX, int pY) {
}

int i = -1;

// Move mouse with key pressed
void onMouseMotion(int pX, int pY) {	// pX, pY are the pixel coordinates of the cursor in the coordinate system of the operation system
	// Convert to normalized device space
	float cX = 2.0f * pX / windowWidth - 1;	// flip y axis
	float cY = 1.0f - 2.0f * pY / windowHeight;	
	if (s==move_line)
	{
		if (i != -1) {
			lines.move(cX, cY, i);
			lines.update();
		}
	}
}
int first = -1;
int second = -1;

int firstline = -1;
int secondline = -1;

// Mouse click event
void onMouse(int button, int state, int pX, int pY) { // pX, pY are the pixel coordinates of the cursor in the coordinate system of the operation system
	// Convert to normalized device space
	float cX = 2.0f * pX / windowWidth - 1;	// flip y axis
	float cY = 1.0f - 2.0f * pY / windowHeight;
	
	char * buttonStat;

	switch (state) {
	case GLUT_DOWN: buttonStat = "pressed";
		switch (button) {
		case GLUT_LEFT_BUTTON:        
			if (s == point)
			{
				points.add(cX, cY); points.update();
			}
			else if (s == line)
			{
				
				if (first != -1) {
					second = points.selectP(cX, cY);
					if (second != -1 && first != second) {
						lines.add(points.getelement(first), points.getelement(first+1), points.getelement(second), points.getelement(second+1));
						lines.update();
						first = -1;
						second = -1;
					}
				}
				else
				{
					first = points.selectP(cX, cY);
				}

			}
			else if (s == move_line)
			{
				i = lines.selectL(cX, cY);
			}
			else if (s == intersection_point)
			{
				if (firstline != -1) {
					secondline = lines.selectL(cX, cY);

					if (secondline != -1 && secondline != firstline) {
						float ix = lines.intersectionP(firstline, secondline).x;
						float iy = lines.intersectionP(firstline, secondline).y;
							if (ix <= 1 && iy <= 1 && ix >= -1 && iy >= -1) {
								points.add(ix, iy);
								points.update();
							}
						firstline = -1;
						secondline = -1;
					}
				}
				else
				{
					firstline = lines.selectL(cX, cY);
				}
			}
			break;
			case GLUT_MIDDLE_BUTTON:  printf("Middle button %s at (%3.2f, %3.2f)\n", buttonStat, cX, cY); break;
			case GLUT_RIGHT_BUTTON:   printf("Right button %s at (%3.2f, %3.2f)\n", buttonStat, cX, cY);  break;
		} break;
	case GLUT_UP:   buttonStat = "released"; 
		switch (button) {
			case GLUT_LEFT_BUTTON:   i = -1;  break;
			case GLUT_MIDDLE_BUTTON:  break;
			case GLUT_RIGHT_BUTTON:   break;
		} break;
	}

}

// Idle event indicating that some time elapsed: do animation here
void onIdle() {
	long time = glutGet(GLUT_ELAPSED_TIME); // elapsed time since the start of the program
}
