import turtle 

t = turtle.Turtle() 

# for background 

# color and speed of turtle 
t.color("black") 
t.speed(10) 

# Move the turtle to the center position
t.penup()  # Lift the pen to move without drawing
t.goto(-150, 100)  # Move to the starting point for centering the house
t.pendown()  # Put the pen down to start drawing

# for creating base of the house 
t.fillcolor('cyan') 
t.begin_fill() 
t.right(90) 
t.forward(250) 
t.left(90) 
t.forward(400) 
t.left(90) 
t.forward(250) 
t.left(90) 
t.forward(400) 
t.right(90) 
t.end_fill() 

# for top of the house 
t.fillcolor('brown') 
t.begin_fill() 
t.right(45) 
t.forward(200) 
t.right(90) 
t.forward(200) 
t.end_fill()

t.fillcolor("pink")
t.begin_fill()
t.left(180) 
t.forward(200) 
t.right(135) 
t.forward(259) 
t.right(90) 
t.forward(142) 
t.end_fill()


# for door and windows 
t.right(90) 
t.forward(400) 
t.left(90) 
t.forward(50) 
t.left(90) 
t.forward(150) 
t.right(90) 
t.forward(200) 
t.right(180) 
t.forward(200) 
t.right(90) 
t.forward(200) 
t.right(90) 
t.forward(150) 
t.right(90) 
t.forward(200) 
t.right(90) 
t.forward(150) 
t.right(90) 
t.forward(100) 
t.right(90) 
t.forward(150) 
t.right(90) 
t.forward(100) 
t.right(90) 
t.forward(75) 
t.right(90) 
t.forward(200) 
t.right(180) 
t.forward(200) 
t.right(90) 
t.forward(75) 
t.left(90) 
t.forward(15) 
t.left(90) 
t.forward(200) 
t.right(90) 
t.forward(15) 
t.right(90) 
t.forward(75) 

# Hide the turtle and finish
t.hideturtle() 
turtle.done()
