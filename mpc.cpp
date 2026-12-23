#include <chrono>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

// Projected gradient descent solves the finite-horizon constrained quadratic program.
// In the browser, JSON is passed in and out of the same C++ solver.
extern "C" {
EMSCRIPTEN_KEEPALIVE
const char* mpc_step(const char* json) {
  static std::string result;
  std::string line(json ? json : "{}");
  double y=0,vy=0,t=0,dt=.05,speed=18,limit=4,q=35,r=3,k=.004;
  int horizon=20,disturbance=line.find("\"disturbance\":true")!=std::string::npos;
  auto number=[&](const char* key,double fallback){std::string token=std::string("\"")+key+"\"";auto p=line.find(token);if(p==std::string::npos)return fallback;p=line.find(':',p);return p==std::string::npos?fallback:std::stod(line.substr(p+1));};
  y=number("y",y);vy=number("vy",vy);t=number("t",t);horizon=(int)number("horizon",horizon);if(horizon<4)horizon=4;if(horizon>40)horizon=40;
  speed=number("speed",speed);limit=number("max_accel",limit);q=number("tracking_weight",q);r=number("control_weight",r);k=number("curvature",k);
  auto begin=std::chrono::steady_clock::now();double B0=.5*dt*dt,B1=dt,curvature=k*speed*speed;
  std::vector<double> u(horizon,0),g(horizon),ys(horizon),err(horizon);for(int i=0;i<horizon;i++)err[i]=.5*curvature*dt*dt*(i+1)*(i+1);
  double spectral=2*r+2*q*B0*B0*horizon*horizon*horizon;
  for(int it=0;it<90;it++){double a=y,b=vy;for(int i=0;i<horizon;i++){ys[i]=a+err[i];a+=dt*b+B0*u[i];b+=B1*u[i];}for(int i=0;i<horizon;i++){g[i]=2*r*u[i];for(int j=i;j<horizon;j++)g[i]+=2*q*ys[j]*(B0+dt*B1*(j-i));u[i]-=g[i]/spectral;if(u[i]>limit)u[i]=limit;if(u[i]<-limit)u[i]=-limit;}}
  double control=u[0],noise=disturbance?.6*std::sin(t*2.1)+.25*std::sin(t*5.2):0,ny=y+dt*vy+B0*(control+noise-curvature),nvy=vy+dt*(control+noise-curvature),rms=std::abs(y+err[0]);
  double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();result="{\"y\":"+std::to_string(ny)+",\"vy\":"+std::to_string(nvy)+",\"u\":"+std::to_string(control)+",\"rms\":"+std::to_string(rms)+",\"compute\":"+std::to_string(ms)+",\"pred\":[";for(int i=0;i<horizon;i++){if(i)result+=",";result+=std::to_string(ys[i]);}result+="]}";return result.c_str();
}
}
#ifndef __EMSCRIPTEN__
int main(){std::string s;while(std::getline(std::cin,s)){if(s.empty())continue;std::cout<<mpc_step(s.c_str())<<std::endl;}}
#endif
