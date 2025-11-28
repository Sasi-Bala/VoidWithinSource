// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonAnimNotifies/SpawnVFXAtSocket.h"
#include "NiagaraFunctionLibrary.h"

void USpawnVFXAtSocket::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	Super::Notify(MeshComp, Animation);

	if (AutoDestroy)
	UNiagaraFunctionLibrary::SpawnSystemAttached(VFX,MeshComp,SocketName,MeshComp->GetSocketLocation(SocketName),MeshComp->GetSocketRotation(SocketName),EAttachLocation::Type::KeepWorldPosition,true,true,ENCPoolMethod::AutoRelease);
	else
	{
		UNiagaraFunctionLibrary::SpawnSystemAttached(VFX,MeshComp,SocketName,MeshComp->GetSocketLocation(SocketName),MeshComp->GetSocketRotation(SocketName),EAttachLocation::Type::KeepWorldPosition,false,true,ENCPoolMethod::AutoRelease);

	}
}
