#this program plots vectors to visualize the phase flow using quiver
#it also plots trajectories for random initial conditions by integrating the
#system.  In this version, we use "odeint" to integrate.

from pylab import *
import random
from scipy.integrate import odeint

#These parameters set up the grid for your quiver vectors
B = 1.15
xmin=0.955
xmax=B
ymin=-B/7.0
ymax=B/6.0
delta=25.0
xran=abs(xmax-xmin)
yran=abs(ymax-ymin)
deltax=xran/delta  #spacing between arrows in x
deltay=yran/delta  #spacing between arrows in y

#create x and y values
xr=arange(xmin,xmax,deltax)
yr=arange(ymin,ymax,deltay)

#make a grid from the x and y values
[xg,yg]=meshgrid(xr,yr)
u=-2.0000

#function that returns [xdot,ydot] for system you are analyzing
#you will want to change this to meet your needs.
def xvecdot(xvec,t):
    return [xvec[1] + u*xvec[0]- xvec[0]*xvec[0] + xvec[0]*xvec[1]*xvec[0], -xvec[0] + 2*xvec[0]*xvec[0] - xvec[0]**3 + u*xvec[1]*xvec[1]]
#Note: For some reason odeint doesn't work unless I include "t" as an argument
#The fuction doesn't depend on t, so it would otherwise not be necessary


#the "0" in the arguments below is because here it doesn't matter what t is.
xdot=xvecdot([xg,yg],0)[0]
ydot=xvecdot([xg,yg],0)[1]*xran/yran

#define unit vector components in each direction
xdotdir = xdot/sqrt(xdot**2+ydot**2)
ydotdir = ydot/sqrt(xdot**2+ydot**2)

#plot vectors tangent to direction of phase flow at the grid points
quiver(xg,yg,xdotdir,ydotdir)


#___________________________________________________________________
#PLOTTING TRAJECTORIES

ntraj=10 #The number of trajectories you want
traj_num=0 #Initializing the first trajectory


end_time = 15 #length of simulation
t=linspace(0,end_time,1000)

# loop to calculate ntraj trajectories

while traj_num<ntraj:

    #choose random starting point for your trajectory
    [x0,y0] = [random.uniform(xmin,xmax), random.uniform(ymin, ymax)]

    solution=odeint(xvecdot,[x0,y0],t)
    #extract x
    x=solution[:,0]
    #extract y
    y=solution[:,1]
    
    #plot this trajectory in phase space 
    plot(x,y)
    
    traj_num=traj_num+1 #increase trajectory number



#label axes and make a title
xlabel('x')
ylabel('y')
title('u=-2.0000')
#set x and y limits for graph
axis([xmin,xmax,ymin,ymax])
savefig('8.b.u-2.0000.png')
#show the plot
show()

