/* Eagle Vision. The game does it in two steps over the finished picture, and its marks (t0) go apart from it: here the marks stay as they are and only what is done to the rest of the picture changes.
   With A = (0,1,1,1)(0,1,1,0) both give the same as the ones of the game */
Texture2D m:register(t0);Texture2D t:register(t1);SamplerState sm:register(s0);SamplerState st:register(s1);
cbuffer e:register(b6){float4 E0,E1,E2;} /* of the game: screen ratio, height, size of the circle, least colour | strength of the marks, darkening, power, bending | colour */
cbuffer g:register(b13){float4 A0,A1,C0,C1,C2,D0,D1;} /* least colour, dark edges, tint, bending | brightness, contrast, marks, - | another colour for red, blue and gold marks; w = 0 leaves the one of the game | clearer marks: redness, strength, inside, glow | width of the edge in points of a 1080 screen, -, -, on */
struct Z{float4 p:SV_Position;float2 u:TEXCOORD0;};
float4 G1(Z i):SV_Target{float3 k=saturate(m.Sample(sm,i.u).xyz*10+max(E0.w,A0.x)),c=t.Sample(st,i.u).xyz;float l=dot(c,float3(.299,.587,.114));return float4(k*(c-l)+l,1);}
/* red, blue or gold, by the colour the game gave it. White glints and anything else stay as they are */
float3 marca(float3 k){float x=max(k.r,max(k.g,k.b));if(x<=0||C0.w+C1.w+C2.w<=0)return k;float3 n=k/x;float az=smoothstep(.15,.45,n.b-n.r),ca=smoothstep(.15,.45,n.r-n.b),d=ca*smoothstep(.42,.60,n.g),r=ca-d;
 return k*(1-r*C0.w-az*C1.w-d*C2.w)+x*(C0.rgb*r*C0.w+C1.rgb*az*C1.w+C2.rgb*d*C2.w);}
/* Clearer marks. In the same picture of marks come the people, the ring under his feet and his own light, all as flat colour over the world: here the middle of each shape lets the world be seen and its edge stays. What the ring says is in how strong each part is, and that is only scaled, so the bright piece that points the way is still the bright one */
float3 claro(float2 u){float3 k=m.Sample(sm,u).xyz;float x=max(k.r,max(k.g,k.b));if(x<=.004)return k;uint w,h;m.GetDimensions(w,h);float2 d=D1.x*h/1080./float2(w,h);float a=x;[unroll]for(int j=0;j<8;j++){float s,c;sincos(j*.785398,s,c);float3 v=m.SampleLevel(sm,u+d*float2(c,s),0).xyz;a=min(a,max(v.r,max(v.g,v.b)));}
 float dentro=saturate(a/x*1.25-.1);float3 n=k/x;float col=smoothstep(.15,.45,max(n.r,max(n.g,n.b))-min(n.r,min(n.g,n.b))),rojo=smoothstep(.15,.45,n.r-n.b)*(1-smoothstep(.42,.60,n.g));
 k=lerp(k,x*float3(.66,.13,.17),rojo*(1-D0.x));return k*lerp(D0.w,D0.y,col)*lerp(1,lerp(D0.z,1,smoothstep(.55,.85,x)*.85),dentro);}
float4 G2(Z i):SV_Target{float2 q=float2(i.u.x,i.u.y*E0.x+E0.y)-.5;float r=pow(max(length(q)*E0.z,1e-6),E1.z);float2 u=i.u+(i.u-.5)*r*E1.w*A0.w;float3 c=t.Sample(st,u).xyz+E2.xyz*A0.z-E1.y*A0.z-r*A0.y;
 if(A1.y!=1||A1.x!=0)c=(max(c,0)-.18)*A1.y+.18+A1.x;return float4(c+marca(D1.w>0?claro(u):m.Sample(sm,u).xyz)*E1.x*A1.z,1);}
