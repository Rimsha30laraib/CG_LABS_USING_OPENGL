#include <GL/glut.h>
//cube
glutWireCube(GLdouble size);
// ex:glutWireCube(10);

//sphere
glutWireSphere(GLdouble radius,GLint nSlices,GLint nStacks);
//torus
glutWireTorus(GLdouble inRad,GLdouble outRad,GLint nSlices);
//teapot
glutWireTeapot(GLdouble size);

//four of the platonic solids 
//tetrahedron
glutWireTetrahedron();
//octahederon
glutWireOctahedron();
//dodecahedron
glutWireDodecahedron();
//icosahedron
glutWireIcosahedron();


//all of the above shapes are centered at origin

//cone
glutWireCone(GLdouble baseRad,GLdouble height,GLint nSlices,GLint nStack);
//tapered cylinder
gluCylinder(GLUquadricObj*qobj,GLdouble baseRad,GLdouble topRad,GLdouble height,GLint nSlices , GLint nStacks);

GLUquadricObj *qobj=gluNewQuadric();//make a quadric object
gluQuadricDrawStyle(qobj,GLU_LINE);//set style to wireframe
gluCylinder(qobj,baseRad,topRad,nSlices,nStacks);//draw Cylinder