#version 450

//Cette fonction se fait exécuter pour chaque vertex

//Le premier attribut de notre vertex, c'est l'attribut a la location 0
layout(location = 0) in vec2 position;
layout(location = 1) in vec3 color;

//Output attribute pour passer la couleur au fragment shader
//Il n'y a aucune association entre les input et output parameters aux mêmes locations
layout(location = 0) out vec3 fragColor;

void main()
{
	//gl_VertexIndex s'incrémente à chaque fois que la fonction est call
	//positions[i] compte pour x et y, reste z (0 front 1 back)
	//La derniere composante sert a dequoi qui est pas encore utile live
	gl_Position = vec4(position, 0.0, 1.0);
	fragColor = color;
}