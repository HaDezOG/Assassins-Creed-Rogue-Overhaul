#include "repo/fondo/fondo.c"
#include <assert.h>
int main(void){
 ID3D11Device *d=NULL; C *c=NULL;
 HRESULT hr=D3D11CreateDevice(NULL,D3D_DRIVER_TYPE_WARP,NULL,0,NULL,0,D3D11_SDK_VERSION,&d,NULL,&c);
 if(FAILED(hr)){printf("WARP %lx\n",hr);return 2;}
 InitializeCriticalSection(&cs);
 const char tail[]="\nRWBuffer<float4> result:register(u0);[numthreads(1,1,1)]void Check(){result[0]=radarInk(float4(1,0,0,.5));result[1]=radarInk(float4(1,.8,0,.4));result[2]=radarInk(float4(1,0,0,1));result[3]=radarInk(float4(0,1,1,.5));}";
 char *full=malloc(sizeof UI+sizeof tail);strcpy(full,UI);strcat(full,tail);
 ID3D10Blob *blob=compila(full,strlen(full),"Check","cs_5_0");free(full);assert(blob);
 ID3D11ComputeShader *csTest=NULL;
 assert(SUCCEEDED(ID3D11Device_CreateComputeShader(d,blob->lpVtbl->GetBufferPointer(blob),blob->lpVtbl->GetBufferSize(blob),NULL,&csTest)));
 blob->lpVtbl->Release(blob);
 D3D11_BUFFER_DESC bd={64,D3D11_USAGE_DEFAULT,D3D11_BIND_UNORDERED_ACCESS,0,0,0};
 ID3D11Buffer *gpu=NULL,*cpu=NULL;
 assert(SUCCEEDED(ID3D11Device_CreateBuffer(d,&bd,NULL,&gpu)));
 bd.Usage=D3D11_USAGE_STAGING;bd.BindFlags=0;bd.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
 assert(SUCCEEDED(ID3D11Device_CreateBuffer(d,&bd,NULL,&cpu)));
 D3D11_UNORDERED_ACCESS_VIEW_DESC ud={0};ud.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;ud.ViewDimension=D3D11_UAV_DIMENSION_BUFFER;ud.Buffer.NumElements=4;
 ID3D11UnorderedAccessView *view=NULL;
 assert(SUCCEEDED(ID3D11Device_CreateUnorderedAccessView(d,(ID3D11Resource*)gpu,&ud,&view)));
 ID3D11DeviceContext_CSSetShader(c,csTest,NULL,0);
 ID3D11DeviceContext_CSSetUnorderedAccessViews(c,0,1,&view,NULL);
 ID3D11DeviceContext_Dispatch(c,1,1,1);
 ID3D11DeviceContext_ClearState(c);
 ID3D11DeviceContext_CopyResource(c,(ID3D11Resource*)cpu,(ID3D11Resource*)gpu);
 D3D11_MAPPED_SUBRESOURCE data;
 assert(SUCCEEDED(ID3D11DeviceContext_Map(c,(ID3D11Resource*)cpu,0,D3D11_MAP_READ,0,&data)));
 float *z=data.pData;
 assert(z[0]>.4 && z[0]<.8 && z[3]>.24f && z[3]<.29f && z[4]<.97 && z[4]>z[5] && z[7]>.19f && z[7]<.23f);
 assert(z[8]==1 && z[9]==0 && z[10]==0 && z[11]==1 && z[12]==0 && z[13]==1 && z[14]==1 && z[15]==.5f);
 printf("PASS radar R %.3f yellow %.3f translucent fills softened, opaque red and cyan unchanged\n",z[0],z[4]);
 ID3D11DeviceContext_Unmap(c,(ID3D11Resource*)cpu,0);
 ID3D11UnorderedAccessView_Release(view);ID3D11Buffer_Release(cpu);ID3D11Buffer_Release(gpu);ID3D11ComputeShader_Release(csTest);
 setbuf(stdout,NULL); puts("create"); void **old=TAB(c); tabla(c);puts("tabla"); assert(ES(c));
 void **known=TAB(c);
 for(int n=0;n<1000;n++){
  *(void ***)c=old;
  assert(restoreTable(c,known));
  assert(TAB(c)==known);
  assert(!restoreTable(c,known));
 }
 void **other=calloc(NSL,sizeof(void *));
 *(void ***)c=other;
 assert(!restoreTable(c,known) && TAB(c)==other);
 *(void ***)c=known;free(other);
 puts("PASS: 1000 context restorations, foreign context preserved");
 D3D11_BUFFER_DESC desc={64,D3D11_USAGE_DEFAULT,D3D11_BIND_CONSTANT_BUFFER,0,0,0};
 ID3D11Buffer *a=NULL,*b=NULL,*out=NULL;
 assert(SUCCEEDED(ID3D11Device_CreateBuffer(d,&desc,NULL,&a)));
 assert(SUCCEEDED(ID3D11Device_CreateBuffer(d,&desc,NULL,&b)));
 puts("buffers");const char src[]="float4 main():SV_TARGET{return float4(1,0,0,1);}";
 ID3D10Blob *code=compila(src,sizeof(src)-1,"main","ps_5_0");
 puts("compile");assert(code); ID3D11PixelShader *shader=NULL;
 assert(SUCCEEDED(ID3D11Device_CreatePixelShader(d,code->lpVtbl->GetBufferPointer(code),code->lpVtbl->GetBufferSize(code),NULL,&shader)));
 puts("shader");cu=cu2=b; O[5]=-1;
 for(int j=0;j<1000;j++){
 UINT slot=12+j%2;
 ID3D11Buffer *orig=j%3?a:NULL;
 ID3D11DeviceContext_PSSetConstantBuffers(c,13,1,&orig);
 ID3D11DeviceContext_GSSetConstantBuffers(c,slot,1,&orig);
 saveGS(c,slot);geo=1;
 ID3D11DeviceContext_GSSetConstantBuffers(c,slot,1,&b);
 assert(pon(c,shader)==2);
 ID3D11DeviceContext_PSGetConstantBuffers(c,13,1,&out);assert(out==b);ID3D11Buffer_Release(out);
 tras(c);
 ID3D11DeviceContext_PSGetConstantBuffers(c,13,1,&out);assert(out==orig);if(out)ID3D11Buffer_Release(out);
 ID3D11DeviceContext_GSGetConstantBuffers(c,slot,1,&out);assert(out==orig);if(out)ID3D11Buffer_Release(out);
 }
 D3D11_BUFFER_DESC dyn={64,D3D11_USAGE_DYNAMIC,D3D11_BIND_CONSTANT_BUFFER,D3D11_CPU_ACCESS_WRITE,0,0};
 ID3D11Buffer *constants=NULL;
 assert(SUCCEEDED(ID3D11Device_CreateBuffer(d,&dyn,NULL,&constants)));
 D3D11_BUFFER_DESC readback={64,D3D11_USAGE_STAGING,0,D3D11_CPU_ACCESS_READ,0,0};
 ID3D11Buffer *copy=NULL;
 assert(SUCCEEDED(ID3D11Device_CreateBuffer(d,&readback,NULL,&copy)));
 cu=cu2=constants;uM=shader;O[5]=2;act.p=shader;act.c=c;
 for(int i=0;i<4;i++){
 Bot=(float)i;if(i==2)uM=NULL;
 D3D11_VIEWPORT vp={0,0,i?2560:1920,1080,0,1};
 ID3D11DeviceContext_RSSetViewports(c,1,&vp);
 assert(pon(c,shader)==2);tras(c);
 ID3D11DeviceContext_CopyResource(c,(ID3D11Resource*)copy,(ID3D11Resource*)constants);
 assert(SUCCEEDED(ID3D11DeviceContext_Map(c,(ID3D11Resource*)copy,0,D3D11_MAP_READ,0,&data)));
 float *v=data.pData;assert(v[4]==1080 && fabs(v[5]-vp.Width/1080)<.0001 && v[8]==2 && v[6]==(float)i);
 ID3D11DeviceContext_Unmap(c,(ID3D11Resource*)copy,0);}
 puts("PASS 1920x1080 -> 2560x1080 style 2 viewport, controller layouts 0-3");
 ID3D11Buffer_Release(copy);ID3D11Buffer_Release(constants);cu=cu2=b;uM=NULL;
 const char *names[]={"P","Q","R","X","N","E","K","Y","O","A","W","M","H","J","C","D","L","I","V","F"};
 for(int i=0;i<20;i++){
 ID3D10Blob *bc=compila(i<18?UI:SOMBRA,i<18?sizeof(UI)-1:sizeof(SOMBRA)-1,names[i],i==18?"vs_5_0":i==8||i==10?"gs_5_0":"ps_5_0");
 if(!bc){printf("FAIL %s\n",names[i]);return 3;}bc->lpVtbl->Release(bc);}
 puts("PASS: 20 shaders");
 ID3D11DeviceContext_PSSetShader(c,shader,NULL,0);
 act.c=c;act.h=PIEZA;act.p=shader;leido=GetTickCount();estado=1;fuente=(u8*)1;
 for(int i=0;i<1000;i++){M.menu=1+(i%2);M.escena=1;
 assert(antes(c,'i',6)==0);}
 assert(M.ui==1000);
 ID3D11DeviceContext_ClearState(c);
 act.h=NUBES;act.p=shader;act.c=c;
 assert(antes(c,'i',6)==0 && !act.h && !act.p);
 puts("PASS stale overlay binding after ClearState");
 fuente=NULL;puts("PASS: 1000 menu/pause HUD transitions");
 puts("loop");estado=-1;assert(!pinta(c));
 puts("pinta");assert(flecha(c)==0);
 ID3D11DeviceContext_ClearState(c);
 assert(ID3D11Buffer_Release(a)==0);assert(ID3D11Buffer_Release(b)==0);
 ID3D11PixelShader_Release(shader);code->lpVtbl->Release(code);
 *(void ***)c=old;ID3D11DeviceContext_Release(c);ID3D11Device_Release(d);
 puts("PASS D3D11 WARP: 1000 PS13 / GS12-13 round trips, null bindings, missing background & cursor");return 0;
}


